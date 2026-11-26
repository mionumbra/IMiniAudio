#include "runtime.hpp"
namespace ima {
struct Lease {Handle handle=0;std::uint64_t count=0;};
template<class T,int Tag> struct Sync {T value{};};
Value control_call(Call& c,std::string_view name,bool& handled){handled=true;
if(name=="ma_rb_acquire_read"){
auto p=c.pointer<ma_rb>(c.arg(0));auto owner=c.arg(0).number<Handle>();auto& entry=c.runtime.registry.inspect(owner);auto& slot=entry.attachments["readLease"];if(slot)throw BindingError("Ring endpoint already acquired");
auto count=c.arg(1).number<size_t>();void* data=nullptr;auto result=ma_rb_acquire_read(p,&count,&data);Handle h=0;
if(result==MA_SUCCESS && count){h=c.adopt<View>(std::make_unique<View>(View{data,checked_bytes(count,1,1),false,true}),{});auto lease=std::make_shared<Lease>();lease->handle=h;lease->count=count;slot=lease;}return Value::Object{{"result",result},{"memory",h},{"count",count}};
}
if(name=="ma_rb_acquire_write"){
auto p=c.pointer<ma_rb>(c.arg(0));auto owner=c.arg(0).number<Handle>();auto& entry=c.runtime.registry.inspect(owner);auto& slot=entry.attachments["writeLease"];if(slot)throw BindingError("Ring endpoint already acquired");
auto count=c.arg(1).number<size_t>();void* data=nullptr;auto result=ma_rb_acquire_write(p,&count,&data);Handle h=0;
if(result==MA_SUCCESS && count){h=c.adopt<View>(std::make_unique<View>(View{data,checked_bytes(count,1,1),true,true}),{});auto lease=std::make_shared<Lease>();lease->handle=h;lease->count=count;slot=lease;}return Value::Object{{"result",result},{"memory",h},{"count",count}};
}
if(name=="ma_rb_available_read"){
auto p=c.pointer<ma_rb>(c.arg(0));
return ma_rb_available_read(p);
}
if(name=="ma_rb_available_write"){
auto p=c.pointer<ma_rb>(c.arg(0));
return ma_rb_available_write(p);
}
if(name=="ma_rb_commit_read"){
auto p=c.pointer<ma_rb>(c.arg(0));auto count=c.arg(1).number<size_t>();auto& attachments=c.runtime.registry.inspect(c.arg(0).number<Handle>()).attachments;auto it=attachments.find("readLease");if(it==attachments.end() || !it->second)throw BindingError("Ring endpoint was not acquired");auto lease=std::static_pointer_cast<Lease>(it->second);if(count>lease->count)throw BindingError("Commit exceeds acquired range");
auto result=ma_rb_commit_read(p,count);if(result==MA_SUCCESS){c.runtime.registry.release(lease->handle);attachments.erase(it);}return result;
}
if(name=="ma_rb_commit_write"){
auto p=c.pointer<ma_rb>(c.arg(0));auto count=c.arg(1).number<size_t>();auto& attachments=c.runtime.registry.inspect(c.arg(0).number<Handle>()).attachments;auto it=attachments.find("writeLease");if(it==attachments.end() || !it->second)throw BindingError("Ring endpoint was not acquired");auto lease=std::static_pointer_cast<Lease>(it->second);if(count>lease->count)throw BindingError("Commit exceeds acquired range");
auto result=ma_rb_commit_write(p,count);if(result==MA_SUCCESS){c.runtime.registry.release(lease->handle);attachments.erase(it);}return result;
}
if(name=="ma_rb_get_subbuffer_offset"){
auto p=c.pointer<ma_rb>(c.arg(0));
return ma_rb_get_subbuffer_offset(p,c.arg(1).number<size_t>());
}
if(name=="ma_rb_get_subbuffer_size"){
auto p=c.pointer<ma_rb>(c.arg(0));
return ma_rb_get_subbuffer_size(p);
}
if(name=="ma_rb_get_subbuffer_stride"){
auto p=c.pointer<ma_rb>(c.arg(0));
return ma_rb_get_subbuffer_stride(p);
}
if(name=="ma_rb_init"){
auto object=std::make_unique<ma_rb>();auto memory=c.pointer<Memory>(c.arg(1),true);
auto required=c.arg(0).number<std::size_t>();if(memory && memory->bytes.size()<required)throw BindingError("Ring backing allocation too small");
auto result=ma_rb_init(c.arg(0).number<size_t>(),memory?memory->bytes.data():nullptr,nullptr,object.get());Handle h=0;
if(result==MA_SUCCESS) {h=c.adopt<ma_rb>(std::move(object),[](ma_rb* p){ma_rb_uninit(p);});c.runtime.registry.inspect(h).capabilities=0;}return status(result,"ringBuffer",h);
}
if(name=="ma_rb_init_ex"){
auto object=std::make_unique<ma_rb>();auto memory=c.pointer<Memory>(c.arg(3),true);
auto required=checked_bytes(c.arg(1).number<std::size_t>(),1,c.arg(2).number<std::size_t>());if(memory && memory->bytes.size()<required)throw BindingError("Ring backing allocation too small");
auto result=ma_rb_init_ex(c.arg(0).number<size_t>(),c.arg(1).number<size_t>(),c.arg(2).number<size_t>(),memory?memory->bytes.data():nullptr,nullptr,object.get());Handle h=0;
if(result==MA_SUCCESS) {h=c.adopt<ma_rb>(std::move(object),[](ma_rb* p){ma_rb_uninit(p);});c.runtime.registry.inspect(h).capabilities=0;}return status(result,"ringBuffer",h);
}
if(name=="ma_rb_pointer_distance"){
auto p=c.pointer<ma_rb>(c.arg(0));
return ma_rb_pointer_distance(p);
}
if(name=="ma_rb_reset"){
auto p=c.pointer<ma_rb>(c.arg(0));
auto& attachments=c.runtime.registry.inspect(c.arg(0).number<Handle>()).attachments;if((attachments.count("readLease") && attachments.at("readLease")) || (attachments.count("writeLease") && attachments.at("writeLease")))throw BindingError("Cannot move ring cursors during a lease");
ma_rb_reset(p);return {};
}
if(name=="ma_rb_seek_read"){
auto p=c.pointer<ma_rb>(c.arg(0));
auto& attachments=c.runtime.registry.inspect(c.arg(0).number<Handle>()).attachments;if((attachments.count("readLease") && attachments.at("readLease")) || (attachments.count("writeLease") && attachments.at("writeLease")))throw BindingError("Cannot move ring cursors during a lease");
return ma_rb_seek_read(p,c.arg(1).number<size_t>());
}
if(name=="ma_rb_seek_write"){
auto p=c.pointer<ma_rb>(c.arg(0));
auto& attachments=c.runtime.registry.inspect(c.arg(0).number<Handle>()).attachments;if((attachments.count("readLease") && attachments.at("readLease")) || (attachments.count("writeLease") && attachments.at("writeLease")))throw BindingError("Cannot move ring cursors during a lease");
return ma_rb_seek_write(p,c.arg(1).number<size_t>());
}
if(name=="ma_rb_uninit"){
c.pointer<ma_rb>(c.arg(0));c.runtime.registry.release(c.arg(0).number<Handle>());return {};
}
if(name=="ma_pcm_rb_acquire_read"){
auto p=c.pointer<ma_pcm_rb>(c.arg(0));auto owner=c.arg(0).number<Handle>();auto& entry=c.runtime.registry.inspect(owner);auto& slot=entry.attachments["readLease"];if(slot)throw BindingError("Ring endpoint already acquired");
auto count=c.arg(1).number<ma_uint32>();void* data=nullptr;auto result=ma_pcm_rb_acquire_read(p,&count,&data);Handle h=0;
if(result==MA_SUCCESS && count){h=c.adopt<View>(std::make_unique<View>(View{data,checked_bytes(count,1,ma_get_bytes_per_frame(p->format,p->channels)),false,true}),{});auto lease=std::make_shared<Lease>();lease->handle=h;lease->count=count;slot=lease;}return Value::Object{{"result",result},{"memory",h},{"count",count}};
}
if(name=="ma_pcm_rb_acquire_write"){
auto p=c.pointer<ma_pcm_rb>(c.arg(0));auto owner=c.arg(0).number<Handle>();auto& entry=c.runtime.registry.inspect(owner);auto& slot=entry.attachments["writeLease"];if(slot)throw BindingError("Ring endpoint already acquired");
auto count=c.arg(1).number<ma_uint32>();void* data=nullptr;auto result=ma_pcm_rb_acquire_write(p,&count,&data);Handle h=0;
if(result==MA_SUCCESS && count){h=c.adopt<View>(std::make_unique<View>(View{data,checked_bytes(count,1,ma_get_bytes_per_frame(p->format,p->channels)),true,true}),{});auto lease=std::make_shared<Lease>();lease->handle=h;lease->count=count;slot=lease;}return Value::Object{{"result",result},{"memory",h},{"count",count}};
}
if(name=="ma_pcm_rb_available_read"){
auto p=c.pointer<ma_pcm_rb>(c.arg(0));
return ma_pcm_rb_available_read(p);
}
if(name=="ma_pcm_rb_available_write"){
auto p=c.pointer<ma_pcm_rb>(c.arg(0));
return ma_pcm_rb_available_write(p);
}
if(name=="ma_pcm_rb_commit_read"){
auto p=c.pointer<ma_pcm_rb>(c.arg(0));auto count=c.arg(1).number<ma_uint32>();auto& attachments=c.runtime.registry.inspect(c.arg(0).number<Handle>()).attachments;auto it=attachments.find("readLease");if(it==attachments.end() || !it->second)throw BindingError("Ring endpoint was not acquired");auto lease=std::static_pointer_cast<Lease>(it->second);if(count>lease->count)throw BindingError("Commit exceeds acquired range");
auto result=ma_pcm_rb_commit_read(p,count);if(result==MA_SUCCESS){c.runtime.registry.release(lease->handle);attachments.erase(it);}return result;
}
if(name=="ma_pcm_rb_commit_write"){
auto p=c.pointer<ma_pcm_rb>(c.arg(0));auto count=c.arg(1).number<ma_uint32>();auto& attachments=c.runtime.registry.inspect(c.arg(0).number<Handle>()).attachments;auto it=attachments.find("writeLease");if(it==attachments.end() || !it->second)throw BindingError("Ring endpoint was not acquired");auto lease=std::static_pointer_cast<Lease>(it->second);if(count>lease->count)throw BindingError("Commit exceeds acquired range");
auto result=ma_pcm_rb_commit_write(p,count);if(result==MA_SUCCESS){c.runtime.registry.release(lease->handle);attachments.erase(it);}return result;
}
if(name=="ma_pcm_rb_get_channels"){
auto p=c.pointer<ma_pcm_rb>(c.arg(0));
return ma_pcm_rb_get_channels(p);
}
if(name=="ma_pcm_rb_get_format"){
auto p=c.pointer<ma_pcm_rb>(c.arg(0));
return ma_pcm_rb_get_format(p);
}
if(name=="ma_pcm_rb_get_sample_rate"){
auto p=c.pointer<ma_pcm_rb>(c.arg(0));
return ma_pcm_rb_get_sample_rate(p);
}
if(name=="ma_pcm_rb_get_subbuffer_offset"){
auto p=c.pointer<ma_pcm_rb>(c.arg(0));
return ma_pcm_rb_get_subbuffer_offset(p,c.arg(1).number<ma_uint32>());
}
if(name=="ma_pcm_rb_get_subbuffer_size"){
auto p=c.pointer<ma_pcm_rb>(c.arg(0));
return ma_pcm_rb_get_subbuffer_size(p);
}
if(name=="ma_pcm_rb_get_subbuffer_stride"){
auto p=c.pointer<ma_pcm_rb>(c.arg(0));
return ma_pcm_rb_get_subbuffer_stride(p);
}
if(name=="ma_pcm_rb_init"){
auto object=std::make_unique<ma_pcm_rb>();auto memory=c.pointer<Memory>(c.arg(3),true);
auto required=checked_bytes(c.arg(2).number<std::size_t>(),c.arg(1).number<ma_uint32>(),ma_get_bytes_per_sample(c.arg(0).number<ma_format>()));if(memory && memory->bytes.size()<required)throw BindingError("Ring backing allocation too small");
auto result=ma_pcm_rb_init(c.arg(0).number<ma_format>(),c.arg(1).number<ma_uint32>(),c.arg(2).number<ma_uint32>(),memory?memory->bytes.data():nullptr,nullptr,object.get());Handle h=0;
if(result==MA_SUCCESS) {h=c.adopt<ma_pcm_rb>(std::move(object),[](ma_pcm_rb* p){ma_pcm_rb_uninit(p);});c.runtime.registry.inspect(h).capabilities=1;}return status(result,"ringBuffer",h);
}
if(name=="ma_pcm_rb_init_ex"){
auto object=std::make_unique<ma_pcm_rb>();auto memory=c.pointer<Memory>(c.arg(5),true);
auto required=checked_bytes(checked_bytes(c.arg(3).number<std::size_t>(),1,c.arg(4).number<std::size_t>()),c.arg(1).number<ma_uint32>(),ma_get_bytes_per_sample(c.arg(0).number<ma_format>()));if(memory && memory->bytes.size()<required)throw BindingError("Ring backing allocation too small");
auto result=ma_pcm_rb_init_ex(c.arg(0).number<ma_format>(),c.arg(1).number<ma_uint32>(),c.arg(2).number<ma_uint32>(),c.arg(3).number<ma_uint32>(),c.arg(4).number<ma_uint32>(),memory?memory->bytes.data():nullptr,nullptr,object.get());Handle h=0;
if(result==MA_SUCCESS) {h=c.adopt<ma_pcm_rb>(std::move(object),[](ma_pcm_rb* p){ma_pcm_rb_uninit(p);});c.runtime.registry.inspect(h).capabilities=1;}return status(result,"ringBuffer",h);
}
if(name=="ma_pcm_rb_pointer_distance"){
auto p=c.pointer<ma_pcm_rb>(c.arg(0));
return ma_pcm_rb_pointer_distance(p);
}
if(name=="ma_pcm_rb_reset"){
auto p=c.pointer<ma_pcm_rb>(c.arg(0));
auto& attachments=c.runtime.registry.inspect(c.arg(0).number<Handle>()).attachments;if((attachments.count("readLease") && attachments.at("readLease")) || (attachments.count("writeLease") && attachments.at("writeLease")))throw BindingError("Cannot move ring cursors during a lease");
ma_pcm_rb_reset(p);return {};
}
if(name=="ma_pcm_rb_seek_read"){
auto p=c.pointer<ma_pcm_rb>(c.arg(0));
auto& attachments=c.runtime.registry.inspect(c.arg(0).number<Handle>()).attachments;if((attachments.count("readLease") && attachments.at("readLease")) || (attachments.count("writeLease") && attachments.at("writeLease")))throw BindingError("Cannot move ring cursors during a lease");
return ma_pcm_rb_seek_read(p,c.arg(1).number<ma_uint32>());
}
if(name=="ma_pcm_rb_seek_write"){
auto p=c.pointer<ma_pcm_rb>(c.arg(0));
auto& attachments=c.runtime.registry.inspect(c.arg(0).number<Handle>()).attachments;if((attachments.count("readLease") && attachments.at("readLease")) || (attachments.count("writeLease") && attachments.at("writeLease")))throw BindingError("Cannot move ring cursors during a lease");
return ma_pcm_rb_seek_write(p,c.arg(1).number<ma_uint32>());
}
if(name=="ma_pcm_rb_set_sample_rate"){
auto p=c.pointer<ma_pcm_rb>(c.arg(0));
ma_pcm_rb_set_sample_rate(p,c.arg(1).number<ma_uint32>());return {};
}
if(name=="ma_pcm_rb_uninit"){
c.pointer<ma_pcm_rb>(c.arg(0));c.runtime.registry.release(c.arg(0).number<Handle>());return {};
}
if(name=="ma_mutex_init"){
auto object=std::make_unique<Sync<ma_mutex,1>>();auto result=ma_mutex_init(&object->value);Handle h=0;if(result==MA_SUCCESS)h=c.adopt<Sync<ma_mutex,1>>(std::move(object),[](Sync<ma_mutex,1>* p){ma_mutex_uninit(&p->value);});return status(result,"object",h);
}
if(name=="ma_mutex_lock"){
auto p=c.pointer<Sync<ma_mutex,1>>(c.arg(0));
ma_mutex_lock(&p->value);return {};
}
if(name=="ma_mutex_uninit"){
c.pointer<Sync<ma_mutex,1>>(c.arg(0));c.runtime.registry.release(c.arg(0).number<Handle>());return {};
}
if(name=="ma_mutex_unlock"){
auto p=c.pointer<Sync<ma_mutex,1>>(c.arg(0));
ma_mutex_unlock(&p->value);return {};
}
if(name=="ma_event_init"){
auto object=std::make_unique<Sync<ma_event,2>>();auto result=ma_event_init(&object->value);Handle h=0;if(result==MA_SUCCESS)h=c.adopt<Sync<ma_event,2>>(std::move(object),[](Sync<ma_event,2>* p){ma_event_uninit(&p->value);});return status(result,"object",h);
}
if(name=="ma_event_signal"){
auto p=c.pointer<Sync<ma_event,2>>(c.arg(0));
return ma_event_signal(&p->value);
}
if(name=="ma_event_uninit"){
c.pointer<Sync<ma_event,2>>(c.arg(0));c.runtime.registry.release(c.arg(0).number<Handle>());return {};
}
if(name=="ma_event_wait"){
auto p=c.pointer<Sync<ma_event,2>>(c.arg(0));
return ma_event_wait(&p->value);
}
if(name=="ma_semaphore_init"){
auto object=std::make_unique<Sync<ma_semaphore,3>>();auto result=ma_semaphore_init(c.arg(0).number<int>(),&object->value);Handle h=0;if(result==MA_SUCCESS)h=c.adopt<Sync<ma_semaphore,3>>(std::move(object),[](Sync<ma_semaphore,3>* p){ma_semaphore_uninit(&p->value);});return status(result,"object",h);
}
if(name=="ma_semaphore_release"){
auto p=c.pointer<Sync<ma_semaphore,3>>(c.arg(0));
return ma_semaphore_release(&p->value);
}
if(name=="ma_semaphore_uninit"){
c.pointer<Sync<ma_semaphore,3>>(c.arg(0));c.runtime.registry.release(c.arg(0).number<Handle>());return {};
}
if(name=="ma_semaphore_wait"){
auto p=c.pointer<Sync<ma_semaphore,3>>(c.arg(0));
return ma_semaphore_wait(&p->value);
}
handled=false;return {};
}
}
