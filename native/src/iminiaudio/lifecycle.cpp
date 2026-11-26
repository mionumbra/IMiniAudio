#include "runtime.hpp"
#include <set>
namespace ima {
void Runtime::adopted(Handle handle) {
 auto& entry=registry.inspect(handle);ma_device* device=nullptr;
 if(entry.type==typeid(ma_device))device=static_cast<ma_device*>(entry.pointer);
 if(entry.type==typeid(ma_engine))device=ma_engine_get_device(static_cast<ma_engine*>(entry.pointer));
 if(entry.type!=typeid(ma_device) && entry.type!=typeid(ma_engine))return;
 bool known=false;
 for(const auto& state:requestedRunning)try{auto& e=registry.inspect(state.first);auto other=e.type==typeid(ma_device)?static_cast<ma_device*>(e.pointer):(e.type==typeid(ma_engine)?ma_engine_get_device(static_cast<ma_engine*>(e.pointer)):nullptr);if(other && other==device)known=true;}catch(const BindingError&){}
 if(device && !known)duckVolumes.erase(device);
 requestedRunning[handle]=device && ma_device_is_started(device);apply_platform_state();
}
void Runtime::apply_platform_state() {
 std::map<ma_device*,bool> desired;std::vector<Handle> dead;
 for(const auto& state:requestedRunning) {
  try {
   auto& entry=registry.inspect(state.first);ma_device* device=nullptr;
   if(entry.type==typeid(ma_device))device=static_cast<ma_device*>(entry.pointer);
   else if(entry.type==typeid(ma_engine))device=ma_engine_get_device(static_cast<ma_engine*>(entry.pointer));
   if(device)desired[device]=desired[device] || state.second;
  }catch(const BindingError&){dead.push_back(state.first);}
 }
 for(auto h:dead)requestedRunning.erase(h);
 for(auto it=duckVolumes.begin();it!=duckVolumes.end();)if(!desired.count(it->first))it=duckVolumes.erase(it);else ++it;
 for(auto state:desired) {
  auto device=state.first;bool run=state.second && !(platformFlags&3);
  if(run && !ma_device_is_started(device)) {auto result=ma_device_start(device);if(result!=MA_SUCCESS){Event e;e.kind=3;e.token=static_cast<std::uint64_t>(static_cast<std::int64_t>(result));events.push(e);}}
  if(!run && ma_device_is_started(device))ma_device_stop(device);
  auto found=duckVolumes.find(device);
  if(platformFlags&4) {if(found==duckVolumes.end()){float volume=1;ma_device_get_master_volume(device,&volume);duckVolumes[device]=volume;ma_device_set_master_volume(device,volume*0.2f);}}
  else if(found!=duckVolumes.end()){ma_device_set_master_volume(device,found->second);duckVolumes.erase(found);}
 }
}
void Runtime::lifecycle(std::uint32_t flags) {
 std::lock_guard<std::recursive_mutex> lock(control);if(flags&~7U)throw BindingError("Unknown platform lifecycle flags");platformFlags=flags;apply_platform_state();
}
ma_result Runtime::request_running(Handle handle,bool running) {
 auto& entry=registry.inspect(handle);ma_device* device=nullptr;
 if(entry.type==typeid(ma_device))device=static_cast<ma_device*>(entry.pointer);
 else if(entry.type==typeid(ma_engine))device=ma_engine_get_device(static_cast<ma_engine*>(entry.pointer));
 else throw BindingError("Expected a device or engine handle");
 if(!device)return MA_INVALID_OPERATION;
 auto result=(running && (platformFlags&3))?MA_SUCCESS:(running?ma_device_start(device):ma_device_stop(device));
 if(result==MA_SUCCESS){
  requestedRunning[handle]=running;
  for(auto& state:requestedRunning)try{auto& e=registry.inspect(state.first);auto other=e.type==typeid(ma_device)?static_cast<ma_device*>(e.pointer):(e.type==typeid(ma_engine)?ma_engine_get_device(static_cast<ma_engine*>(e.pointer)):nullptr);if(other==device)state.second=running;}catch(const BindingError&){}
  apply_platform_state();
 }return result;
}
ma_result Runtime::set_master_volume(Handle handle,float volume) {
 auto device=registry.get<ma_device>(handle);if(!std::isfinite(volume) || volume<0)throw BindingError("Master volume must be finite and non-negative");
 auto result=ma_device_set_master_volume(device,(platformFlags&4)?volume*0.2f:volume);if(result==MA_SUCCESS && (platformFlags&4))duckVolumes[device]=volume;return result;
}
}
