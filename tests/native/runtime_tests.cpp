#include "iminiaudio/runtime.hpp"
#include <iostream>
#include <cmath>
#include <cstdlib>
#include <fstream>
#include <iterator>
#ifdef _WIN32
#include <windows.h>
#include <crtdbg.h>
#endif
int run_tests() {
    ima::Value enumValue(ma_format_f32);
    if(enumValue.number<int>() != static_cast<int>(ma_format_f32)) { std::cerr<<"IMINIAUDIO_ENUM_FAILURE expected="<<static_cast<int>(ma_format_f32)<<" actual="<<enumValue.number<int>()<<"\n"; return 101; }
    if(ima::Value(UINT64_MAX).number<std::uint64_t>()!=UINT64_MAX) return 102;
    if(ima::Value(std::uint64_t{9007199254740993ULL}).number<std::uint64_t>()!=9007199254740993ULL) return 103;
    try {ima::Value(-1).number<std::uint64_t>();return 104;}catch(const ima::BindingError&){}
    try {ima::Value(18446744073709551616.0).number<std::uint64_t>();return 105;}catch(const ima::BindingError&){}
    try {ima::Value(0.5).number<int>();return 106;}catch(const ima::BindingError&){}
    ima::Value allBits(ima::Value::Object{{"__imaUint64",ima::Value::Array{UINT32_MAX,UINT32_MAX}}});
    if(allBits.number<std::uint64_t>()!=UINT64_MAX)return 114;
    try{allBits.number<std::uint32_t>();return 115;}catch(const ima::BindingError&){}
    ima::Runtime r;
    auto v=r.invoke("ma_version_string");
    if(v.string()!="0.11.26") return 1;
    auto config=r.invoke("ma_waveform_config_init",{ma_format_f32,1,48000,ma_waveform_type_sine,0.25,440.0});
    auto init=r.invoke("ma_waveform_init",{config});
    std::cerr<<"waveform format="<<config.at("format").number<unsigned>()<<" initResult="<<init.at("result").number<int>()<<"\n";
    auto handle=init.at("waveform");
    if(init.at("result").number<int>()!=MA_SUCCESS) return 2;
    std::vector<float> pcm(480);
    auto read=r.invoke("ma_waveform_read_pcm_frames",{handle,ima::Value::Object{{"buffer",0}},480},{{reinterpret_cast<std::byte*>(pcm.data()),pcm.size()*sizeof(float)}});
    if(read.at("framesRead").number<unsigned>()!=480) return 3;
    double energy=0; for(auto x:pcm) { if(std::abs(x)>0.25001f) return 4; energy+=x*x; }
    if(energy<1) return 5;
    r.invoke("ma_waveform_uninit",{handle});
    try {r.invoke("ma_waveform_set_frequency",{handle,220});return 6;}catch(const ima::BindingError&){}

    // PCM size validation happens before miniaudio touches the destination.
    auto config2=r.invoke("ma_waveform_config_init",{ma_format_f32,1,48000,ma_waveform_type_sine,0.25,440.0});
    auto wave=r.invoke("ma_waveform_init",{config2}).at("waveform");
    try {r.invoke("ma_waveform_read_pcm_frames",{wave,ima::Value::Object{{"buffer",0}},481},{{reinterpret_cast<std::byte*>(pcm.data()),pcm.size()*sizeof(float)}});return 7;}catch(const ima::BindingError&){}
    auto engineConfig=r.invoke("ma_engine_config_init");
    std::get<ima::Value::Object>(engineConfig.data)["noDevice"]=1;
    std::get<ima::Value::Object>(engineConfig.data)["channels"]=1;
    std::get<ima::Value::Object>(engineConfig.data)["sampleRate"]=48000;
    auto engineInit=r.invoke("ma_engine_init",{engineConfig});
    if(engineInit.at("result").number<int>()!=0) return 8;
    auto engine=engineInit.at("engine");
    auto sound=r.invoke("ma_sound_init_from_data_source",{engine,wave,0,0}).at("sound");
    r.invoke("ma_sound_start",{sound});
    std::fill(pcm.begin(),pcm.end(),0);
    r.invoke("ma_engine_read_pcm_frames",{engine,ima::Value::Object{{"buffer",0}},480},{{reinterpret_cast<std::byte*>(pcm.data()),pcm.size()*sizeof(float)}});
    energy=0;for(auto x:pcm)energy+=x*x;if(energy<1)return 9;
    try {r.invoke("ma_waveform_uninit",{wave});return 10;}catch(const ima::BindingError&){}
    try {r.invoke("ma_engine_uninit",{engine});return 11;}catch(const ima::BindingError&){}
    r.invoke("ma_sound_uninit",{sound});r.invoke("ma_engine_uninit",{engine});r.invoke("ma_waveform_uninit",{wave});
    auto encoderConfig=r.invoke("ma_encoder_config_init",{ma_encoding_format_wav,ma_format_f32,1,48000});
    auto encoderInit=r.invoke("ma_encoder_init_file",{"iminiaudio-test.wav",encoderConfig});
    if(encoderInit.at("result").number<int>()!=0)return 12;
    auto encoder=encoderInit.at("encoder");
    auto written=r.invoke("ma_encoder_write_pcm_frames",{encoder,ima::Value::Object{{"buffer",0}},480},{{reinterpret_cast<std::byte*>(pcm.data()),pcm.size()*sizeof(float)}});
    if(written.at("framesWritten").number<unsigned>()!=480)return 13;
    r.invoke("ma_encoder_uninit",{encoder});
    auto decoderConfig=r.invoke("ma_decoder_config_init",{ma_format_f32,1,48000});
    auto decoderInit=r.invoke("ma_decoder_init_file",{"iminiaudio-test.wav",decoderConfig});
    if(decoderInit.at("result").number<int>()!=0)return 14;
    auto decoder=decoderInit.at("decoder");std::vector<float> decoded(480);
    auto decodedResult=r.invoke("ma_decoder_read_pcm_frames",{decoder,ima::Value::Object{{"buffer",0}},480},{{reinterpret_cast<std::byte*>(decoded.data()),decoded.size()*sizeof(float)}});
    if(decodedResult.at("framesRead").number<unsigned>()!=480)return 15;
    for(size_t i=0;i<480;++i)if(std::abs(decoded[i]-pcm[i])>0.000001f)return 16;
    auto format=r.invoke("ma_decoder_get_data_format",{decoder});if(format.at("channels").number<unsigned>()!=1)return 17;
    r.invoke("ma_decoder_uninit",{decoder});
    std::ifstream encodedFile("iminiaudio-test.wav",std::ios::binary);std::vector<char> encoded((std::istreambuf_iterator<char>(encodedFile)),{});
    auto memoryDecoderInit=r.invoke("ma_decoder_init_memory",{ima::Value::Object{{"buffer",0}},encoded.size(),decoderConfig},{{reinterpret_cast<std::byte*>(encoded.data()),encoded.size()}});
    if(memoryDecoderInit.at("result").number<int>()!=MA_SUCCESS)return 116;
    auto memoryDecoder=memoryDecoderInit.at("decoder");std::fill(encoded.begin(),encoded.end(),0);
    auto memoryFormat=r.invoke("ma_data_source_get_data_format",{memoryDecoder});if(memoryFormat.at("channels").number<unsigned>()!=1)return 117;
    r.invoke("ma_decoder_uninit",{memoryDecoder});
    auto filterConfig=r.invoke("ma_lpf2_config_init",{ma_format_f32,1,48000,1000.0,0.707});
    auto filterInit=r.invoke("ma_lpf2_init",{filterConfig});if(filterInit.at("result").number<int>()!=0)return 18;
    auto filter=filterInit.at("lPF");
    r.invoke("ma_lpf2_process_pcm_frames",{filter,ima::Value::Object{{"buffer",0}},ima::Value::Object{{"buffer",1}},480},{{reinterpret_cast<std::byte*>(decoded.data()),decoded.size()*sizeof(float)},{reinterpret_cast<std::byte*>(pcm.data()),pcm.size()*sizeof(float)}});
    for(auto x:decoded)if(!std::isfinite(x))return 19;
    r.invoke("ma_lpf2_uninit",{filter});
    auto contextInit=r.invoke("ma_context_init",{ima::Value::Array{ma_backend_null},ima::Value{}});if(contextInit.at("result").number<int>()!=0)return 20;
    auto context=contextInit.at("context");
    auto queue=r.invoke("ima_pcm_queue_create",{ma_format_f32,1,4096});
    r.invoke("ima_pcm_queue_write",{queue,ima::Value::Object{{"buffer",0}},480},{{reinterpret_cast<std::byte*>(pcm.data()),pcm.size()*sizeof(float)}});
    auto deviceConfig=r.invoke("ma_device_config_init",{ma_device_type_playback});
    std::get<ima::Value::Object>(deviceConfig.data)["sampleRate"]=48000;
    auto deviceInit=r.invoke("ma_device_init",{context,deviceConfig,queue,0});if(deviceInit.at("result").number<int>()!=0)return 21;
    auto device=deviceInit.at("device");if(r.invoke("ma_device_start",{device}).number<int>()!=0)return 22;
    try{r.invoke("ima_pcm_queue_read",{queue,ima::Value::Object{{"buffer",0}},1},{{reinterpret_cast<std::byte*>(pcm.data()),pcm.size()*sizeof(float)}});return 23;}catch(const ima::BindingError&){}

    r.lifecycle(1);if(r.invoke("ma_device_is_started",{device}).number<unsigned>())return 107;
    r.invoke("ma_device_start",{device});if(r.invoke("ma_device_is_started",{device}).number<unsigned>())return 108;
    r.lifecycle(0);if(!r.invoke("ma_device_is_started",{device}).number<unsigned>())return 109;
    r.lifecycle(4);r.invoke("ma_device_set_master_volume",{device,0.5});
    if(std::abs(r.invoke("ma_device_get_master_volume",{device}).at("volume").number<float>()-0.1f)>0.001)return 110;
    r.lifecycle(0);if(std::abs(r.invoke("ma_device_get_master_volume",{device}).at("volume").number<float>()-0.5f)>0.001)return 111;
    r.lifecycle(1);r.invoke("ma_device_stop",{device});r.lifecycle(0);if(r.invoke("ma_device_is_started",{device}).number<unsigned>())return 112;
    r.invoke("ma_device_stop",{device});r.invoke("ma_device_uninit",{device});r.invoke("ima_pcm_queue_free",{queue});r.invoke("ma_context_uninit",{context});
    r.shutdown();if(r.registry.live_count()!=0)return 24;
    std::cout<<"IMINIAUDIO_RUNTIME_RESULT checks=40 failures=0\n";
    return 0;
}

int main() {
#ifdef _WIN32
    SetErrorMode(SEM_FAILCRITICALERRORS | SEM_NOGPFAULTERRORBOX);
    _set_abort_behavior(0, _WRITE_ABORT_MSG | _CALL_REPORTFAULT);
#ifdef _DEBUG
    _CrtSetReportMode(_CRT_ASSERT, _CRTDBG_MODE_FILE);
    _CrtSetReportFile(_CRT_ASSERT, _CRTDBG_FILE_STDERR);
#endif
#endif
    try { auto code=run_tests();if(code)std::cerr<<"IMINIAUDIO_RUNTIME_FAILURE code="<<code<<"\n";return code; }
    catch(const std::exception& error) { std::cerr<<"IMINIAUDIO_RUNTIME_FAILURE "<<error.what()<<"\n"; return 100; }
}
