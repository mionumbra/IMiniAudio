#include "iminiaudio/runtime.hpp"
#include <iostream>
#include <fstream>
#include <iterator>
#include <cmath>
#include <cstdlib>
#ifdef _WIN32
#include <windows.h>
#include <crtdbg.h>
#endif
static unsigned checks=0;
static void require(bool good,const char* label){++checks;if(!good)throw std::runtime_error(label);}
int run(){
 ima::Runtime runtime;
 auto invoke=[&](std::string_view name,ima::Value::Array args=ima::Value::Array{},std::vector<ima::Buffer> buffers=std::vector<ima::Buffer>{}){return runtime.invoke(name,args,buffers);};
 auto config=invoke("ma_decoder_config_init",{ma_format_f32,1,48000});
 for(const char* suffix:{"wav","flac","mp3","ogg"}) {
  auto path=std::string(IMA_FIXTURE_DIR)+"/sine."+suffix;
  std::ifstream file(path,std::ios::binary);std::vector<char> encoded((std::istreambuf_iterator<char>(file)),{});require(!encoded.empty(),"fixture exists");
  auto result=invoke("ma_decoder_init_memory",{ima::Value::Object{{"buffer",0}},encoded.size(),config},{{reinterpret_cast<std::byte*>(encoded.data()),encoded.size()}});
  require(result.at("result").number<int>()==MA_SUCCESS,"memory decoder init");auto decoder=result.at("decoder");std::fill(encoded.begin(),encoded.end(),0);
  std::vector<float> pcm(6000);auto descriptor=ima::Value::Object{{"buffer",0}};std::vector<ima::Buffer> output{{reinterpret_cast<std::byte*>(pcm.data()),pcm.size()*sizeof(float)}};
  auto read=invoke("ma_data_source_read_pcm_frames",{decoder,descriptor,6000},output);auto frames=read.at("framesRead").number<size_t>();
  require(frames>=4000 && frames<=6000,"decoded frame count");double energy=0;for(size_t i=0;i<frames;++i){require(std::isfinite(pcm[i]) && std::abs(pcm[i])<0.5f,"finite decoded amplitude");energy+=pcm[i]*pcm[i];}
  require(energy>80 && energy<250,"decoded signal energy");
  require(invoke("ma_decoder_seek_to_pcm_frame",{decoder,100}).number<int>()==MA_SUCCESS,"decoder rewind");invoke("ma_decoder_uninit",{decoder});
  std::cout<<"IMINIAUDIO_CODEC format="<<suffix<<" frames="<<frames<<" energy="<<energy<<"\n";
 }
 runtime.shutdown();require(runtime.registry.live_count()==0,"codec handles released");std::cout<<"IMINIAUDIO_CODECS_RESULT checks="<<checks<<" failures=0\n";return 0;
}
int main(){
#ifdef _WIN32
 SetErrorMode(SEM_FAILCRITICALERRORS|SEM_NOGPFAULTERRORBOX);_set_abort_behavior(0,_WRITE_ABORT_MSG|_CALL_REPORTFAULT);
#ifdef _DEBUG
 _CrtSetReportMode(_CRT_ASSERT,_CRTDBG_MODE_FILE);_CrtSetReportFile(_CRT_ASSERT,_CRTDBG_FILE_STDERR);
#endif
#endif
 try{return run();}catch(const std::exception& e){std::cerr<<"IMINIAUDIO_CODECS_FAILURE checks="<<checks<<" error="<<e.what()<<"\n";return 1;}
}
