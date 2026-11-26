#include "runtime.hpp"
#include <cstring>
#include <codecvt>
#include <locale>
namespace ima {
const char* Call::text(const Value& v) {
    if(v.null()) return nullptr;
    auto p=std::make_shared<std::string>(v.string());
    if(p->find('\0')!=std::string::npos) throw BindingError("String contains NUL");
    retained.push_back(p); return p->c_str();
}
const wchar_t* Call::wide(const Value& v) {
    if(v.null())return nullptr;
    auto p=std::make_shared<std::wstring>();
    if constexpr(sizeof(wchar_t)==2) *p=std::wstring_convert<std::codecvt_utf8_utf16<wchar_t>>{}.from_bytes(v.string());
    else *p=std::wstring_convert<std::codecvt_utf8<wchar_t>>{}.from_bytes(v.string());
    if(p->find(L'\0')!=std::wstring::npos)throw BindingError("Wide string contains NUL");retained.push_back(p);return p->c_str();
}
Buffer Call::buffer(const Value& v,std::size_t required,bool nullable) {
    if(v.null()) { if(nullable) return {nullptr,0}; throw BindingError("Expected a buffer slice"); }
    const auto& o=v.object(); const auto index=v.at("buffer").number<std::size_t>();
    if(index>=buffers.size()) throw BindingError("Buffer index out of range");
    std::size_t offset=0; if(auto it=o.find("offset");it!=o.end()) offset=it->second.number<std::size_t>();
    const auto& b=buffers[index];
    if(offset>b.size || required>b.size-offset) throw BindingError("PCM buffer slice is too small");
    if(!b.data && (required||offset)) throw BindingError("Invalid buffer address");
    return {b.data?b.data+offset:nullptr,b.size-offset};
}
void* Call::polymorphic(const Value& v,std::uint32_t capability,bool optional) {
    if(v.null()) {if(optional)return nullptr;throw BindingError("Null polymorphic handle");}
    auto h=v.number<Handle>();auto& entry=runtime.registry.inspect(h);
    if((entry.capabilities&capability)!=capability) throw BindingError("Native handle does not implement the requested interface");
    auto mapped=entry.attachments.find("pcmMap");if(mapped!=entry.attachments.end() && mapped->second)throw BindingError("Unmap PCM memory before using its data-source interface");
    dependencies.push_back(h);return entry.pointer;
}
void Call::commit() {
    if(!retainOwner || retained.empty())return;
    auto& entry=runtime.registry.inspect(retainOwner);
    for(auto h:dependencies)if(h!=retainOwner && std::find(entry.dependencies.begin(),entry.dependencies.end(),h)==entry.dependencies.end()) {
        runtime.registry.check_link(retainOwner,h);entry.dependencies.push_back(h);
    }
    entry.keep_alive.insert(entry.keep_alive.end(),retained.begin(),retained.end());
}
Value Runtime::invoke(std::string_view name,const Value::Array& args,const std::vector<Buffer>& buffers) {
    std::lock_guard<std::recursive_mutex> lock(control);
    Call call{*this,args,buffers};call.name=name;bool handled=false;
    auto v=manual_call(call,name,handled); if(handled) return v;
    v=generated_call(call,name);call.commit();return v;
}
void Runtime::shutdown() { std::lock_guard<std::recursive_mutex> lock(control); registry.shutdown();requestedRunning.clear();duckVolumes.clear(); Event event; while(events.pop(event)) {} }
}
