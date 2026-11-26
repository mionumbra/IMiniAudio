#include "iminiaudio/runtime.hpp"
#include <iostream>
#include <cstdlib>
#include <cstring>
#ifdef _WIN32
#include <windows.h>
#include <crtdbg.h>
#endif
static int checks=0;
static void require(bool ok,const char* label){++checks;if(!ok)throw std::runtime_error(label);}
template<class F>static void rejects(F action,const char* label){bool rejected=false;try{action();}catch(const ima::BindingError&){rejected=true;}require(rejected,label);}
struct Harness {
 ima::Runtime runtime;
 ima::Value call(std::string_view name,ima::Value::Array args={},std::vector<ima::Buffer> buffers={}){return runtime.invoke(name,args,buffers);}
 ima::Value engine(){auto config=call("ma_engine_config_init");auto& fields=std::get<ima::Value::Object>(config.data);fields["noDevice"]=true;fields["channels"]=1;fields["sampleRate"]=48000;return call("ma_engine_init",{config}).at("engine");}
 ima::Value wave(){return call("ma_waveform_init",{call("ma_waveform_config_init",{ma_format_f32,1,48000,ma_waveform_type_sine,0.25,440.0})}).at("waveform");}
};
static void alias_owner(){
 Harness h;auto a=h.wave(),b=h.wave();h.call("ma_data_source_set_next",{a,b});
 auto alias=h.call("ma_data_source_get_next",{a});h.call("ma_data_source_set_next",{a,0});
 auto& deps=h.runtime.registry.inspect(alias.number<ima::Handle>()).dependencies;
 require(std::find(deps.begin(),deps.end(),b.number<ima::Handle>())!=deps.end(),"getter alias must depend on its actual owner after unlink");
 auto engine=h.engine();auto sound=h.call("ma_sound_init_from_data_source",{engine,alias,0,0}).at("sound");
 rejects([&]{h.call("ma_waveform_uninit",{b});},"sound through alias must pin actual data-source owner");
 h.call("ma_sound_uninit",{sound});h.call("ma_waveform_uninit",{b});
 rejects([&]{h.call("ma_data_source_get_next",{alias});},"owner destruction invalidates getter alias");
 h.call("ma_waveform_uninit",{a});h.call("ma_engine_uninit",{engine});
}
static void pcm_replace(){
 Harness h;float input[4]={0.1f,0.2f,0.3f,0.4f};auto desc=ima::Value(ima::Value::Object{{"buffer",0}});
 std::vector<ima::Buffer> buffers{{reinterpret_cast<std::byte*>(input),sizeof(input)}};
 auto source=h.call("ma_audio_buffer_ref_init",{ma_format_f32,1,desc,4},buffers).at("audioBufferRef");auto engine=h.engine();
 auto sound=h.call("ma_sound_init_from_data_source",{engine,source,0,0}).at("sound");h.call("ma_sound_set_looping",{sound,true});h.call("ma_sound_start",{sound});
 rejects([&]{h.call("ma_audio_buffer_ref_set_data",{source,desc,4},buffers);},"PCM replacement with a live reader must be rejected");
 h.call("ma_sound_stop",{sound});
 rejects([&]{h.call("ma_audio_buffer_ref_set_data",{source,desc,4},buffers);},"stopped reader still pins PCM replacement");
 h.call("ma_sound_uninit",{sound});input[0]=0.75f;h.call("ma_audio_buffer_ref_set_data",{source,desc,4},buffers);input[0]=0.9f;
 h.call("ma_audio_buffer_ref_set_data",{source,desc,4},buffers);input[0]=0;
 auto mapped=h.call("ma_audio_buffer_ref_map",{source,1});h.call("ima_memory_read",{mapped.at("memory"),0,desc,4},buffers);
 require(input[0]==0.9f,"quiescent PCM replacement retains the latest copy");h.call("ma_audio_buffer_ref_unmap",{source,1});
 h.call("ma_audio_buffer_ref_uninit",{source});h.call("ma_engine_uninit",{engine});
}
static void eof_unmap(bool reference){
 Harness h;float input[4]={};auto desc=ima::Value(ima::Value::Object{{"buffer",0}});std::vector<ima::Buffer> buffers{{reinterpret_cast<std::byte*>(input),sizeof(input)}};
 auto prefix=std::string(reference?"ma_audio_buffer_ref_":"ma_audio_buffer_");ima::Value source;
 if(reference)source=h.call(prefix+"init",{ma_format_f32,1,desc,4},buffers).at("audioBufferRef");
 else{auto config=h.call("ma_audio_buffer_config_init",{ma_format_f32,1,4,desc});source=h.call(prefix+"init",{config},buffers).at("audioBuffer");}
 auto mapped=h.call(prefix+"map",{source,4});require(mapped.at("frameCount").number<unsigned>()==4,"full PCM map range");
 require(h.call(prefix+"unmap",{source,4}).number<int>()==MA_AT_END,"EOF unmap preserves upstream return code");
 require(h.call(prefix+"seek_to_pcm_frame",{source,0}).number<int>()==MA_SUCCESS,"EOF unmap releases parent lease");
 rejects([&]{h.call("ima_memory_size",{mapped.at("memory")});},"EOF unmap invalidates memory view");h.call(prefix+"uninit",{source});
}
static void concrete_capability(){
 Harness h;auto engine=h.engine();auto graph=h.call("ma_engine_get_node_graph",{engine});
 require(h.call("ma_node_get_output_bus_count",{graph}).number<unsigned>()==1,"borrowed engine graph retains node capability");
 h.call("ma_engine_uninit",{engine});rejects([&]{h.call("ma_node_get_output_bus_count",{graph});},"borrowed engine graph invalidates with engine");
}
struct ResamplingState {unsigned initialized=0,processed=0;};
static ResamplingState resamplingState;
static ma_result custom_heap(void*,const ma_resampler_config*,size_t* bytes){*bytes=0;return MA_SUCCESS;}
static ma_result custom_init(void* user,const ma_resampler_config* config,void*,ma_resampling_backend** backend){
 if(config->format!=ma_format_f32 || config->channels!=1 || config->sampleRateIn!=config->sampleRateOut)return MA_INVALID_ARGS;
 ++static_cast<ResamplingState*>(user)->initialized;*backend=user;return MA_SUCCESS;
}
static void custom_uninit(void*,ma_resampling_backend*,const ma_allocation_callbacks*){}
static ma_result custom_process(void* user,ma_resampling_backend*,const void* input,ma_uint64* inCount,void* output,ma_uint64* outCount){
 auto count=(std::min)(*inCount,*outCount);if(input && output)std::memcpy(output,input,static_cast<size_t>(count)*sizeof(float));*inCount=count;*outCount=count;++static_cast<ResamplingState*>(user)->processed;return MA_SUCCESS;
}
static ma_result custom_rate(void*,ma_resampling_backend*,ma_uint32 input,ma_uint32 output){return input==output?MA_SUCCESS:MA_INVALID_ARGS;}
static ma_result custom_reset(void*,ma_resampling_backend*){return MA_SUCCESS;}
static void nested_provider(){
 static ma_resampling_backend_vtable table{custom_heap,custom_init,custom_uninit,custom_process,custom_rate,nullptr,nullptr,nullptr,nullptr,custom_reset};
 auto provider=std::make_shared<ima::NativeProviderV1>();provider->name="review-resampling";provider->entries["vtable"]=&table;provider->entries["state"]=static_cast<void*>(&resamplingState);ima::register_native_provider(provider);
 auto ref=[](const char* entry){return ima::Value(ima::Value::Object{{"provider","review-resampling"},{"entry",entry}});};
 Harness h;auto config=h.call("ma_engine_config_init");auto& fields=std::get<ima::Value::Object>(config.data);fields["noDevice"]=true;fields["channels"]=1;fields["sampleRate"]=48000;
 auto& resampling=std::get<ima::Value::Object>(fields["pitchResampling"].data);resampling["algorithm"]=ma_resample_algorithm_custom;resampling["pBackendVTable"]=ref("vtable");resampling["pBackendUserData"]=ref("state");
 auto engine=h.call("ma_engine_init",{config}).at("engine");auto nodeConfig=h.call("ma_engine_node_config_init",{engine,ma_engine_node_type_sound,0});auto soundConfig=h.call("ma_sound_config_init_2",{engine});
 for(auto copied:{nodeConfig.at("resampling"),soundConfig.at("pitchResampling")}){
  require(!copied.at("pBackendVTable").null(),"config factory preserves nested provider vtable");require(copied.at("pBackendVTable").at("entry").string()=="vtable","nested vtable provider identity");
  require(copied.at("pBackendUserData").at("entry").string()=="state","nested userdata provider identity");
  auto& data=std::get<ima::Value::Object>(copied.data);data["format"]=ma_format_f32;data["channels"]=1;data["sampleRateIn"]=48000;data["sampleRateOut"]=48000;
  auto result=h.call("ma_resampler_init",{copied});require(result.at("result").number<int>()==MA_SUCCESS,"copied nested provider initializes custom resampler");
  float input[4]={0.1f,0.2f,0.3f,0.4f},output[4]={};ma_uint64 inCount=4,outCount=4;
  auto native=h.runtime.registry.get<ma_resampler>(result.at("resampler").number<ima::Handle>());
  require(ma_resampler_process_pcm_frames(native,input,&inCount,output,&outCount)==MA_SUCCESS && output[3]==input[3],"copied provider executes custom resampling");h.call("ma_resampler_uninit",{result.at("resampler")});
 }
 require(resamplingState.initialized==2 && resamplingState.processed==2,"custom provider invoked after both config roundtrips");h.call("ma_engine_uninit",{engine});
}
int main(){
#ifdef _WIN32
 SetErrorMode(SEM_FAILCRITICALERRORS|SEM_NOGPFAULTERRORBOX);_set_abort_behavior(0,_WRITE_ABORT_MSG|_CALL_REPORTFAULT);
#ifdef _DEBUG
 _CrtSetReportMode(_CRT_ASSERT,_CRTDBG_MODE_FILE);_CrtSetReportFile(_CRT_ASSERT,_CRTDBG_FILE_STDERR);
#endif
#endif
 int failures=0;
 for(auto test:{std::pair<const char*,std::function<void()>>{"alias_owner",alias_owner},{"pcm_replace",pcm_replace},{"ref_eof_unmap",[]{eof_unmap(true);}},{"buffer_eof_unmap",[]{eof_unmap(false);}},{"concrete_capability",concrete_capability},{"nested_provider",nested_provider}}){
  try{test.second();}catch(const std::exception& error){++failures;std::cerr<<"IMINIAUDIO_REVIEW_FAILURE case="<<test.first<<" error="<<error.what()<<"\n";}
 }
 std::cout<<"IMINIAUDIO_REVIEW_RESULT checks="<<checks<<" failures="<<failures<<"\n";return failures?1:0;
}
