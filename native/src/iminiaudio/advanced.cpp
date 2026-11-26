#include "codecs.generated.hpp"
#include <cstring>
namespace ima {
struct MapLease {Handle view=0;ma_uint64 frames=0;};
struct PageState {Handle parent=0;bool attached=false;};
static View memory_view(Call& c,const Value& value) {
 auto h=value.number<Handle>();auto& entry=c.runtime.registry.inspect(h);c.dependencies.push_back(h);
 if(entry.type==typeid(Memory)){auto p=c.runtime.registry.get<Memory>(h);return {p->bytes.data(),p->bytes.size(),true};}
 auto view=c.runtime.registry.get<View>(h);if(view->leased)throw BindingError("Cannot create another view from an active PCM lease");return *view;
}
Value advanced_call(Call& c,std::string_view name,bool& handled) {
 handled=true;
 if(name=="ma_audio_buffer_map" || name=="ma_audio_buffer_ref_map") {
  auto owner=c.arg(0).number<Handle>();auto& slot=c.runtime.registry.inspect(owner).attachments["pcmMap"];if(slot)throw BindingError("Audio buffer is already mapped");
  void* pointer=nullptr;auto frames=c.arg(1).number<ma_uint64>();ma_format format{};ma_uint32 channels=0;ma_result result;
  if(name=="ma_audio_buffer_map"){auto p=c.pointer<ma_audio_buffer>(c.arg(0));format=p->ref.format;channels=p->ref.channels;result=ma_audio_buffer_map(p,&pointer,&frames);}
  else{auto p=c.pointer<ma_audio_buffer_ref>(c.arg(0));format=p->format;channels=p->channels;result=ma_audio_buffer_ref_map(p,&pointer,&frames);}
  Handle h=0;if(result==MA_SUCCESS && frames){h=c.adopt<View>(std::make_unique<View>(View{pointer,checked_bytes(frames,channels,ma_get_bytes_per_sample(format)),false,true}),{});auto lease=std::make_shared<MapLease>();lease->view=h;lease->frames=frames;slot=lease;}
  return Value::Object{{"result",result},{"memory",h},{"frameCount",frames}};
 }
 if(name=="ma_audio_buffer_unmap" || name=="ma_audio_buffer_ref_unmap") {
  auto owner=c.arg(0).number<Handle>();auto& attachments=c.runtime.registry.inspect(owner).attachments;auto it=attachments.find("pcmMap");if(it==attachments.end() || !it->second)throw BindingError("Audio buffer was not mapped");
  auto lease=std::static_pointer_cast<MapLease>(it->second);auto frames=c.arg(1).number<ma_uint64>();if(frames>lease->frames)throw BindingError("Unmap exceeds mapped frames");
  auto result=name=="ma_audio_buffer_unmap"?ma_audio_buffer_unmap(c.pointer<ma_audio_buffer>(c.arg(0)),frames):ma_audio_buffer_ref_unmap(c.pointer<ma_audio_buffer_ref>(c.arg(0)),frames);
  if(result==MA_SUCCESS || result==MA_AT_END){c.runtime.registry.release(lease->view);attachments.erase(it);}return result;
 }
 if(name=="ma_offset_pcm_frames_ptr" || name=="ma_offset_pcm_frames_const_ptr") {
  auto source=memory_view(c,c.arg(0));auto format=c.arg(2).number<ma_format>();auto channels=c.arg(3).number<ma_uint32>();auto bytes=checked_bytes(c.arg(1).number<ma_uint64>(),channels,ma_get_bytes_per_sample(format));
  if(bytes>source.bytes)throw BindingError("PCM pointer offset exceeds native allocation");if(name=="ma_offset_pcm_frames_ptr" && !source.writable)throw BindingError("Native view is read-only");
  return c.adopt<View>(std::make_unique<View>(View{static_cast<std::byte*>(source.pointer)+bytes,source.bytes-bytes,source.writable && name=="ma_offset_pcm_frames_ptr"}),{});
 }
 if(name=="ma_rb_get_subbuffer_ptr" || name=="ma_pcm_rb_get_subbuffer_ptr") {
  auto input=memory_view(c,c.arg(2));auto index=c.arg(1).number<size_t>();size_t offset=0,size=0;
  if(name=="ma_rb_get_subbuffer_ptr"){auto rb=c.pointer<ma_rb>(c.arg(0));if(index>=rb->subbufferCount)throw BindingError("Subbuffer index out of range");offset=ma_rb_get_subbuffer_offset(rb,index);size=ma_rb_get_subbuffer_size(rb);}
  else{auto rb=c.pointer<ma_pcm_rb>(c.arg(0));if(index>=rb->rb.subbufferCount)throw BindingError("Subbuffer index out of range");offset=ma_rb_get_subbuffer_offset(&rb->rb,index);size=ma_rb_get_subbuffer_size(&rb->rb);}
  if(offset>input.bytes || size>input.bytes-offset)throw BindingError("Subbuffer view exceeds native allocation");return c.adopt<View>(std::make_unique<View>(View{static_cast<std::byte*>(input.pointer)+offset,size,input.writable}),{});
 }
 if(name=="ma_channel_converter_get_input_channel_map" || name=="ma_channel_converter_get_output_channel_map" || name=="ma_data_converter_get_input_channel_map" || name=="ma_data_converter_get_output_channel_map" || name=="ma_spatializer_listener_get_channel_map") {
  ma_channel map[MA_MAX_CHANNELS]{};ma_uint32 channels=0;ma_result result=MA_SUCCESS;
  if(name=="ma_spatializer_listener_get_channel_map"){auto p=c.pointer<ma_spatializer_listener>(c.arg(0));channels=p->config.channelsOut;auto source=ma_spatializer_listener_get_channel_map(p);if(source)std::memcpy(map,source,channels*sizeof(ma_channel));}
  else if(name.substr(0,20)=="ma_channel_converter") {auto p=c.pointer<ma_channel_converter>(c.arg(0));bool input=name=="ma_channel_converter_get_input_channel_map";channels=input?p->channelsIn:p->channelsOut;result=input?ma_channel_converter_get_input_channel_map(p,map,MA_MAX_CHANNELS):ma_channel_converter_get_output_channel_map(p,map,MA_MAX_CHANNELS);}
  else {auto p=c.pointer<ma_data_converter>(c.arg(0));bool input=name=="ma_data_converter_get_input_channel_map";channels=input?p->channelsIn:p->channelsOut;result=input?ma_data_converter_get_input_channel_map(p,map,MA_MAX_CHANNELS):ma_data_converter_get_output_channel_map(p,map,MA_MAX_CHANNELS);}
  if(channels>MA_MAX_CHANNELS)throw BindingError("Channel count exceeds maximum");Value::Array values;for(ma_uint32 i=0;i<channels;++i)values.push_back(map[i]);return status(result,"channelMap",std::move(values));
 }
 if(name=="ma_paged_audio_buffer_data_allocate_page" || name=="ma_paged_audio_buffer_data_allocate_and_append_page") {
  auto p=c.pointer<ma_paged_audio_buffer_data>(c.arg(0));auto parent=c.arg(0).number<Handle>();auto frames=c.arg(1).number<ma_uint64>();
  auto size=checked_bytes(frames,p->channels,ma_get_bytes_per_sample(p->format));if(size>SIZE_MAX-sizeof(ma_paged_audio_buffer_page))throw BindingError("Page allocation size overflow");
  auto input=c.arg(2).null()?Buffer{nullptr,0}:c.buffer(c.arg(2),size);ma_paged_audio_buffer_page* page=nullptr;auto result=ma_paged_audio_buffer_data_allocate_page(p,frames,input.data,nullptr,&page);Handle h=0;
  if(result==MA_SUCCESS) {
   if(!input.data && size)ma_silence_pcm_frames(page->pAudioData,frames,p->format,p->channels);
   auto state=std::make_shared<PageState>();state->parent=parent;
   h=c.runtime.registry.own_raw<ma_paged_audio_buffer_page>(page,{parent},[state](ma_paged_audio_buffer_page* q){if(!state->attached)ma_free(q,nullptr);});c.runtime.registry.inspect(h).attachments["pageState"]=state;
   if(name=="ma_paged_audio_buffer_data_allocate_and_append_page") {result=ma_paged_audio_buffer_data_append_page(p,page);if(result==MA_SUCCESS){state->attached=true;auto& e=c.runtime.registry.inspect(h);e.owned=false;e.destroy={};}else c.runtime.registry.release(h);return result;}
  }
  return status(result,"page",h);
 }
 if(name=="ma_paged_audio_buffer_data_append_page" || name=="ma_paged_audio_buffer_data_free_page") {
  auto p=c.pointer<ma_paged_audio_buffer_data>(c.arg(0));auto page=c.pointer<ma_paged_audio_buffer_page>(c.arg(1));auto h=c.arg(1).number<Handle>();auto& entry=c.runtime.registry.inspect(h);auto it=entry.attachments.find("pageState");
  if(it==entry.attachments.end())throw BindingError("Page is a borrowed list view");auto state=std::static_pointer_cast<PageState>(it->second);if(state->parent!=c.arg(0).number<Handle>() || state->attached)throw BindingError("Page is already attached or belongs to another list");
  if(name=="ma_paged_audio_buffer_data_free_page"){c.runtime.registry.release(h);return MA_SUCCESS;}
  auto result=ma_paged_audio_buffer_data_append_page(p,page);if(result==MA_SUCCESS){state->attached=true;entry.owned=false;entry.destroy={};}return result;
 }
 if(name=="ma_resource_manager_register_decoded_data" || name=="ma_resource_manager_register_decoded_data_w" || name=="ma_resource_manager_register_encoded_data" || name=="ma_resource_manager_register_encoded_data_w") {
  auto p=c.pointer<ma_resource_manager>(c.arg(0));bool decoded=name.find("decoded_data")!=std::string_view::npos;bool wide=name.back()=='w';size_t bytes=0;
  if(decoded)bytes=checked_bytes(c.arg(3).number<ma_uint64>(),c.arg(5).number<ma_uint32>(),ma_get_bytes_per_sample(c.arg(4).number<ma_format>()));else bytes=c.arg(3).number<size_t>();
  auto input=c.buffer(c.arg(2),bytes);auto memory=copy_bytes(input.data,bytes);ma_result result;
  if(decoded){auto frames=c.arg(3).number<ma_uint64>();auto format=c.arg(4).number<ma_format>();auto channels=c.arg(5).number<ma_uint32>();auto rate=c.arg(6).number<ma_uint32>();result=wide?ma_resource_manager_register_decoded_data_w(p,c.wide(c.arg(1)),memory->data(),frames,format,channels,rate):ma_resource_manager_register_decoded_data(p,c.text(c.arg(1)),memory->data(),frames,format,channels,rate);}
  else result=wide?ma_resource_manager_register_encoded_data_w(p,c.wide(c.arg(1)),memory->data(),bytes):ma_resource_manager_register_encoded_data(p,c.text(c.arg(1)),memory->data(),bytes);
  if(result==MA_SUCCESS){auto& entry=c.runtime.registry.inspect(c.arg(0).number<Handle>());entry.keep_alive.push_back(memory);entry.keep_alive.insert(entry.keep_alive.end(),c.retained.begin(),c.retained.end());}return result;
 }
 handled=false;return {};
}
}
