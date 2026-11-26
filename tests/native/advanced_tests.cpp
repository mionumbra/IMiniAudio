#include "iminiaudio/runtime.hpp"
#include <iostream>
#include <cstdarg>
#include <cstdlib>
#ifdef _WIN32
#include <windows.h>
#include <crtdbg.h>
#endif
static int checks=0;
static void require(bool value,const char* label){++checks;if(!value)throw std::runtime_error(label);}
template<class F>static void rejects(F action,const char* label){bool rejected=false;try{action();}catch(const ima::BindingError&){rejected=true;}require(rejected,label);}
static std::vector<std::string> messages;
static void log_message(void*,ma_uint32,const char* message){messages.push_back(message);}
static ma_result consume_va(const std::function<ma_result(va_list)>& consume,const char* last,...){va_list list;va_start(list,last);auto result=consume(list);va_end(list);return result;}
int run(){
 ima::Runtime runtime;
 auto call=[&](std::string_view name,ima::Value::Array args=ima::Value::Array{},std::vector<ima::Buffer> buffers=std::vector<ima::Buffer>{}){return runtime.invoke(name,args,buffers);};
 std::vector<std::byte> bytes(256);for(size_t i=0;i<bytes.size();++i)bytes[i]=static_cast<std::byte>(i);
 auto descriptor=ima::Value(ima::Value::Object{{"buffer",0}});std::vector<ima::Buffer> buffer{{bytes.data(),bytes.size()}};
 auto ring=call("ma_rb_init",{64,ima::Value{}}).at("ringBuffer");auto write=call("ma_rb_acquire_write",{ring,32});
 require(write.at("count").number<size_t>()==32,"ring write range");auto writable=write.at("memory");
 rejects([&]{call("ima_handle_free",{writable});},"active ring lease needs commit");
 call("ima_memory_write",{writable,0,descriptor,32},buffer);
 rejects([&]{call("ma_rb_uninit",{ring});},"ring free during lease");
 rejects([&]{call("ma_rb_commit_write",{ring,33});},"ring overcommit");
 call("ma_rb_commit_write",{ring,32});rejects([&]{call("ima_memory_size",{writable});},"stale committed view");
 auto read=call("ma_rb_acquire_read",{ring,32});require(read.at("count").number<size_t>()==32,"ring read range");
 auto readable=read.at("memory");rejects([&]{call("ima_memory_write",{readable,0,descriptor,1},buffer);},"read lease is immutable");
 std::fill(bytes.begin(),bytes.end(),std::byte{0});call("ima_memory_read",{readable,0,descriptor,32},buffer);
 require(bytes[17]==std::byte{17},"ring content");call("ma_rb_commit_read",{ring,32});require(call("ma_rb_acquire_read",{ring,1}).at("count").number<size_t>()==0,"empty ring range");call("ma_rb_reset",{ring});call("ma_rb_uninit",{ring});
 auto memory=call("ma_aligned_malloc",{256,64});auto view=call("ma_offset_pcm_frames_const_ptr",{memory,4,ma_format_f32,2});
 require(call("ima_memory_size",{view}).number<size_t>()==224,"offset native view");
 rejects([&]{call("ima_memory_write",{view,0,descriptor,1},buffer);},"const native view");
 rejects([&]{call("ma_free",{memory});},"view pins backing memory");call("ima_handle_free",{view});call("ma_aligned_free",{memory});
 std::vector<float> samples(64,0.5f);std::vector<ima::Buffer> pcm{{reinterpret_cast<std::byte*>(samples.data()),samples.size()*sizeof(float)}};
 auto reference=call("ma_audio_buffer_ref_init",{ma_format_f32,1,descriptor,64},pcm).at("audioBufferRef");
 std::fill(samples.begin(),samples.end(),0);auto mapped=call("ma_audio_buffer_ref_map",{reference,16});auto pcmView=mapped.at("memory");
 require(mapped.at("frameCount").number<unsigned>()==16,"audio map frame limit");
 rejects([&]{call("ma_audio_buffer_ref_unmap",{reference,17});},"audio map overcommit");
 rejects([&]{call("ma_audio_buffer_ref_seek_to_pcm_frame",{reference,0});},"mapped source cannot move");
 rejects([&]{call("ma_data_source_seek_to_pcm_frame",{reference,0});},"mapped polymorphic source cannot move");
 rejects([&]{call("ima_handle_free",{pcmView});},"mapped view needs unmap");
 call("ima_memory_read",{pcmView,0,descriptor,64},pcm);require(samples[0]==0.5f && samples[15]==0.5f,"copied retained PCM survives caller edits");
 call("ma_audio_buffer_ref_unmap",{reference,16});rejects([&]{call("ima_memory_size",{pcmView});},"unmap invalidates view");call("ma_audio_buffer_ref_uninit",{reference});
 auto engineConfig=call("ma_engine_config_init");auto fields=engineConfig.object();fields["noDevice"]=true;fields["channels"]=1;fields["sampleRate"]=48000;
 auto engine=call("ma_engine_init",{ima::Value(fields)}).at("engine");auto nodeConfig=call("ma_engine_node_config_init",{engine,ma_engine_node_type_sound,0});
 auto nodeFields=nodeConfig.object();nodeFields["channelsIn"]=1;nodeFields["channelsOut"]=1;nodeConfig=ima::Value(nodeFields);
 auto heapSize=call("ma_engine_node_get_heap_size",{nodeConfig}).at("heapSizeInBytes").number<size_t>();auto heap=call("ima_memory_alloc",{heapSize});
 auto nodeResult=call("ma_engine_node_init_preallocated",{nodeConfig,heap});require(nodeResult.at("result").number<int>()==MA_SUCCESS,"preallocated engine node init");auto node=nodeResult.at("object");
 require(call("ma_node_get_output_bus_count",{node}).number<unsigned>()==1,"preallocated node interface capability");
 rejects([&]{call("ima_memory_free",{heap});},"preallocated node pins heap");call("ma_engine_node_uninit",{node});call("ima_memory_free",{heap});call("ma_engine_uninit",{engine});
 auto config=call("ma_channel_converter_config_init",{ma_format_f32,2,ima::Value::Array{MA_CHANNEL_FRONT_LEFT},1,ima::Value{},ma_channel_mix_mode_default});
 rejects([&]{call("ma_channel_converter_init",{config});},"channel-map length guard");
 auto data=call("ma_paged_audio_buffer_data_init",{ma_format_f32,1}).at("data");auto page=call("ma_paged_audio_buffer_data_allocate_page",{data,16,descriptor},pcm).at("page");
 require(call("ma_paged_audio_buffer_data_append_page",{data,page}).number<int>()==0,"page append");
 rejects([&]{call("ma_paged_audio_buffer_data_free_page",{data,page});},"attached page cannot be freed");call("ma_paged_audio_buffer_data_uninit",{data});
 rejects([&]{call("ma_paged_audio_buffer_data_append_page",{data,page});},"stale page list");
 auto provider=std::make_shared<ima::NativeProviderV1>();provider->name="tests";provider->entries["log"]=static_cast<ma_log_callback_proc>(log_message);
 provider->entries["va"]=ima::NativeVaListProviderV1([](const auto& consume){return consume_va(consume,"",7,"ok");});ima::register_native_provider(provider);
 auto ref=[](const char* entry){return ima::Value(ima::Value::Object{{"provider","tests"},{"entry",entry}});};
 auto log=call("ma_log_init").at("log");auto callback=call("ma_log_callback_init",{ref("log"),ima::Value{}});
 require(call("ma_log_register_callback",{log,callback}).number<int>()==0,"native log callback registration");
 require(call("ma_log_postf",{log,MA_LOG_LEVEL_INFO,"n=%d s=%s",ima::Value::Array{7,"ok"}}).number<int>()==0,"printf array formatting");
 require(call("ma_log_postv",{log,MA_LOG_LEVEL_INFO,"n=%d s=%s",ref("va")}).number<int>()==0,"native va_list provider");
 require(messages.size()==2 && messages[0]=="n=7 s=ok" && messages[1]==messages[0],"log callback content");
 rejects([&]{call("ma_log_postv",{log,MA_LOG_LEVEL_INFO,"x",ref("log")});},"provider exact type validation");
 call("ma_log_uninit",{log});
 auto vfs=call("ma_default_vfs_init").at("vfs");auto file=call("ma_vfs_open",{vfs,"iminiaudio-vfs.bin",MA_OPEN_MODE_WRITE}).at("file");
 require(call("ma_vfs_write",{vfs,file,descriptor,32},buffer).at("bytesWritten").number<size_t>()==32,"VFS write");
 rejects([&]{call("ima_handle_free",{vfs});},"file pins VFS");call("ma_vfs_close",{vfs,file});
 file=call("ma_vfs_open",{vfs,"iminiaudio-vfs.bin",MA_OPEN_MODE_READ}).at("file");
 require(call("ma_vfs_info",{vfs,file}).at("info").at("sizeInBytes").number<size_t>()==32,"VFS file info");call("ma_vfs_close",{vfs,file});call("ima_handle_free",{vfs});
 runtime.shutdown();require(runtime.registry.live_count()==0,"shutdown frees all handles");std::cout<<"IMINIAUDIO_ADVANCED_RESULT checks="<<checks<<" failures=0\n";return 0;
}
int main(){
#ifdef _WIN32
 SetErrorMode(SEM_FAILCRITICALERRORS|SEM_NOGPFAULTERRORBOX);_set_abort_behavior(0,_WRITE_ABORT_MSG|_CALL_REPORTFAULT);
#ifdef _DEBUG
 _CrtSetReportMode(_CRT_ASSERT,_CRTDBG_MODE_FILE);_CrtSetReportFile(_CRT_ASSERT,_CRTDBG_FILE_STDERR);
#endif
#endif
 try{return run();}catch(const std::exception& e){std::cerr<<"IMINIAUDIO_ADVANCED_FAILURE checks="<<checks<<" error="<<e.what()<<"\n";return 1;}
}
