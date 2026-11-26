#include "codecs.generated.hpp"
#include <cstring>
namespace ima {
struct VfsFile {ma_vfs* vfs;ma_vfs_file file;bool open=true;};
Value storage_call(Call& c,std::string_view name,bool& handled) {
 handled=true;
 if(name=="ma_default_vfs_init") {
  auto vfs=std::make_unique<ma_default_vfs>();auto result=ma_default_vfs_init(vfs.get(),nullptr);Handle h=0;
  if(result==MA_SUCCESS){h=c.adopt<ma_default_vfs>(std::move(vfs),{});c.runtime.registry.inspect(h).capabilities=8;}return status(result,"vfs",h);
 }
 if(name=="ma_vfs_open" || name=="ma_vfs_open_w") {
  auto vfs=c.polymorphic(c.arg(0),8);ma_vfs_file file{};auto mode=c.arg(2).number<ma_uint32>();
  auto result=name=="ma_vfs_open"?ma_vfs_open(vfs,c.text(c.arg(1)),mode,&file):ma_vfs_open_w(vfs,c.wide(c.arg(1)),mode,&file);Handle h=0;
  if(result==MA_SUCCESS)h=c.adopt<VfsFile>(std::make_unique<VfsFile>(VfsFile{vfs,file}),[](VfsFile* p){if(p->open)ma_vfs_close(p->vfs,p->file);});return status(result,"file",h);
 }
 if(name=="ma_vfs_close" || name=="ma_vfs_read" || name=="ma_vfs_write" || name=="ma_vfs_seek" || name=="ma_vfs_tell" || name=="ma_vfs_info") {
  auto vfs=c.polymorphic(c.arg(0),8);auto file=c.pointer<VfsFile>(c.arg(1));if(file->vfs!=vfs)throw BindingError("File belongs to a different VFS");
  if(name=="ma_vfs_close") {auto result=ma_vfs_close(vfs,file->file);file->open=false;c.runtime.registry.release(c.arg(1).number<Handle>());return result;}
  if(name=="ma_vfs_seek")return ma_vfs_seek(vfs,file->file,c.arg(2).number<ma_int64>(),c.arg(3).number<ma_seek_origin>());
  if(name=="ma_vfs_tell") {ma_int64 cursor=0;auto result=ma_vfs_tell(vfs,file->file,&cursor);return status(result,"cursor",cursor);}
  if(name=="ma_vfs_info") {ma_file_info info{};auto result=ma_vfs_info(vfs,file->file,&info);return status(result,"info",Codec<ma_file_info>::write(c,info));}
  auto size=c.arg(3).number<size_t>();auto buffer=c.buffer(c.arg(2),size);size_t transferred=0;
  auto result=name=="ma_vfs_read"?ma_vfs_read(vfs,file->file,buffer.data,size,&transferred):ma_vfs_write(vfs,file->file,buffer.data,size,&transferred);
  return status(result,name=="ma_vfs_read"?"bytesRead":"bytesWritten",transferred);
 }
 if(name=="ma_vfs_open_and_read_file") {
  auto vfs=c.polymorphic(c.arg(0),8);void* data=nullptr;size_t size=0;auto result=ma_vfs_open_and_read_file(vfs,c.text(c.arg(1)),&data,&size,nullptr);
  std::unique_ptr<void,void(*)(void*)> cleanup(data,[](void* p){ma_free(p,nullptr);});Handle h=0;
  if(result==MA_SUCCESS){auto memory=std::make_unique<Memory>(size);if(size)std::memcpy(memory->bytes.data(),data,size);h=c.adopt<Memory>(std::move(memory),{});}
  return Value::Object{{"result",result},{"memory",h},{"size",size}};
 }
 if(name=="ma_decode_file" || name=="ma_decode_memory" || name=="ma_decode_from_vfs") {
  size_t index=name=="ma_decode_file"?1:2;auto config=c.config<ma_decoder_config>(c.arg(index));
  if(!config)throw BindingError("Whole-file decoding requires an explicit decoder config");
  ma_uint64 frames=0;void* output=nullptr;ma_result result;
  if(name=="ma_decode_file")result=ma_decode_file(c.text(c.arg(0)),config,&frames,&output);
  else if(name=="ma_decode_from_vfs")result=ma_decode_from_vfs(c.polymorphic(c.arg(0),8),c.text(c.arg(1)),config,&frames,&output);
  else {auto size=c.arg(1).number<size_t>();auto b=c.buffer(c.arg(0),size);result=ma_decode_memory(b.data,size,config,&frames,&output);}
  auto allocator=config->allocationCallbacks;
  auto deleter=[allocator](void* p){ma_free(p,&allocator);};std::unique_ptr<void,decltype(deleter)> cleanup(output,deleter);Handle h=0;size_t size=0;
  if(result==MA_SUCCESS) {
   size=checked_bytes(frames,config->channels,ma_get_bytes_per_sample(config->format));auto memory=std::make_unique<Memory>(size);if(size)std::memcpy(memory->bytes.data(),output,size);h=c.adopt<Memory>(std::move(memory),{});
  }
  return Value::Object{{"result",result},{"memory",h},{"frameCount",frames},{"bytes",size},{"config",Codec<ma_decoder_config>::write(c,*config)}};
 }

 if(name=="ma_audio_buffer_config_init") {
  auto config=ma_audio_buffer_config_init(c.arg(0).number<ma_format>(),c.arg(1).number<ma_uint32>(),c.arg(2).number<ma_uint64>(),nullptr,nullptr);
  auto output=Codec<ma_audio_buffer_config>::write(c,config);std::get<Value::Object>(output.data)["pData"]=c.arg(3);return output;
 }
 if(name=="ma_audio_buffer_alloc_and_init") {
  auto config=c.config<ma_audio_buffer_config>(c.arg(0));ma_audio_buffer* buffer=nullptr;auto result=ma_audio_buffer_alloc_and_init(config,&buffer);Handle h=0;
  if(result==MA_SUCCESS) {h=c.runtime.registry.own_raw<ma_audio_buffer>(buffer,c.dependencies,[](ma_audio_buffer* p){ma_audio_buffer_uninit_and_free(p);});auto& e=c.runtime.registry.inspect(h);e.keep_alive=std::move(c.retained);e.capabilities=1;}
  return status(result,"audioBuffer",h);
 }
 if(name=="ma_audio_buffer_uninit_and_free") {c.pointer<ma_audio_buffer>(c.arg(0));c.runtime.registry.release(c.arg(0).number<Handle>());return {};}
 if(name=="ma_audio_buffer_ref_init" || name=="ma_audio_buffer_ref_set_data") {
  ma_format format{};ma_uint32 channels=0;ma_uint64 frames=0;ma_audio_buffer_ref* buffer=nullptr;size_t dataIndex=0;
  if(name=="ma_audio_buffer_ref_init") {format=c.arg(0).number<ma_format>();channels=c.arg(1).number<ma_uint32>();frames=c.arg(3).number<ma_uint64>();dataIndex=2;}
  else {buffer=c.pointer<ma_audio_buffer_ref>(c.arg(0));if(c.runtime.registry.has_owned_dependents(c.arg(0).number<Handle>()))throw BindingError("Release all data-source consumers before replacing PCM data");format=buffer->format;channels=buffer->channels;frames=c.arg(2).number<ma_uint64>();dataIndex=1;}
  auto size=checked_bytes(frames,channels,ma_get_bytes_per_sample(format));auto b=c.buffer(c.arg(dataIndex),size);auto memory=copy_bytes(b.data,size);
  if(buffer) {ma_audio_buffer_ref_set_data(buffer,memory->data(),frames);c.runtime.registry.inspect(c.arg(0).number<Handle>()).attachments["pcmData"]=memory;return {};}
  auto object=std::make_unique<ma_audio_buffer_ref>();auto result=ma_audio_buffer_ref_init(format,channels,memory->data(),frames,object.get());Handle h=0;
  if(result==MA_SUCCESS){c.retained.push_back(memory);h=c.adopt<ma_audio_buffer_ref>(std::move(object),[](ma_audio_buffer_ref* p){ma_audio_buffer_ref_uninit(p);});c.runtime.registry.inspect(h).capabilities=1;}return status(result,"audioBufferRef",h);
 }
 handled=false;return {};
}
}
