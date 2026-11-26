#pragma once
#include "value.hpp"
#include "miniaudio.h"
#include "providers.hpp"
#include <mutex>
#include <unordered_map>
namespace ima {
struct Buffer { std::byte* data; std::size_t size; };
inline std::shared_ptr<std::vector<std::byte>> copy_bytes(const void* data,std::size_t size) {
    auto bytes=std::make_shared<std::vector<std::byte>>(size);if(size){if(!data)throw BindingError("Null input bytes");std::memcpy(bytes->data(),data,size);}return bytes;
}
struct Memory {
    std::vector<std::byte> allocation;
    struct Bytes {std::byte* pointer;std::size_t length;std::byte* data(){return pointer;}std::size_t size()const{return length;}} bytes;
    static std::size_t capacity(std::size_t size,std::size_t alignment) {if(!alignment || (alignment&(alignment-1)) || alignment>1048576 || size>SIZE_MAX-alignment) throw BindingError("Invalid native memory alignment or size");return size+alignment;}
    explicit Memory(std::size_t size,std::size_t alignment=16):allocation(capacity(size,alignment)),bytes{nullptr,size} {
        if(!alignment || (alignment&(alignment-1)) || alignment>1048576 || size>SIZE_MAX-alignment) throw BindingError("Invalid native memory alignment or size");
        auto pointer=reinterpret_cast<std::uintptr_t>(allocation.data());bytes.pointer=reinterpret_cast<std::byte*>((pointer+alignment-1)&~(alignment-1));
    }
};
struct View {void* pointer;std::size_t bytes;bool writable;bool leased=false;};
template<class T> struct NativeCallback {T pointer;};
struct Runtime;
struct Call {
    Runtime& runtime;
    const Value::Array& args;
    const std::vector<Buffer>& buffers;
    std::string_view name;
    Handle retainOwner=0;
    void commit();
    std::vector<Handle> dependencies;
    std::vector<std::shared_ptr<void>> retained;
    const Value& arg(std::size_t i) const { static const Value none; return i<args.size()?args[i]:none; }
    template<class T> T* pointer(const Value& v, bool optional=false);
    const char* text(const Value& v);
    const wchar_t* wide(const Value& v);
    void* polymorphic(const Value&,std::uint32_t capability,bool optional=false);
    template<class T> T provider(const Value& v);
    Buffer buffer(const Value& v, std::size_t required, bool nullable=false);
    template<class T> T* config(const Value& v);
    template<class T> Handle adopt(std::unique_ptr<T> value, std::function<void(T*)> uninit);
};
template<class T, class Enable=void> struct Codec;
template<class T> struct Codec<T,std::enable_if_t<std::is_arithmetic_v<T> || std::is_enum_v<T>>> {
    static void read(Call&,const Value& v,T& out) { out=v.number<T>(); }
    static Value write(Call&,const T& v,Handle=0) { if constexpr(std::is_enum_v<T>) return static_cast<std::underlying_type_t<T>>(v); else return v; }
};
// Pointer fields are encoded explicitly by generated codecs; no native address is exposed.
struct Runtime {
    ~Runtime() {try {shutdown();} catch(...) {}}
    Registry registry;
    EventQueue events{1024};
    std::recursive_mutex control;
    std::uint32_t platformFlags=0;
    std::map<Handle,bool> requestedRunning;
    std::map<ma_device*,float> duckVolumes;
    void lifecycle(std::uint32_t flags);
    void adopted(Handle handle);
    ma_result request_running(Handle handle,bool running);
    ma_result set_master_volume(Handle handle,float volume);
    void apply_platform_state();
    Value invoke(std::string_view name,const Value::Array& args={},const std::vector<Buffer>& buffers={});
    void shutdown();
};
template<class T> struct Codec<T*> {
    static void read(Call& c,const Value& v,T*& out) { out=c.pointer<T>(v,true); }
    static Value write(Call& c,T* const& v,Handle parent=0) { return v && parent ? Value(c.runtime.registry.borrow(v,parent)) : Value(); }
};
template<class T> T Call::provider(const Value& v) {
    if(v.null())return T{};
    if(std::holds_alternative<Value::Object>(v.data))return resolve_native_provider<T>(v,retained);
    auto h=v.number<Handle>();dependencies.push_back(h);return runtime.registry.get<NativeCallback<T>>(h)->pointer;
}
template<class T> T* Call::pointer(const Value& v,bool optional) {
    if(v.null()) { if(optional) return nullptr; throw BindingError("Null native handle"); }
    auto h=v.number<Handle>();
    if constexpr(std::is_same_v<std::remove_const_t<T>,ma_audio_buffer> || std::is_same_v<std::remove_const_t<T>,ma_audio_buffer_ref>) {
        auto& e=runtime.registry.inspect(h);auto it=e.attachments.find("pcmMap");
        if(it!=e.attachments.end() && it->second && name!="ma_audio_buffer_unmap" && name!="ma_audio_buffer_ref_unmap")throw BindingError("Unmap PCM memory before using its parent buffer");
    }
    dependencies.push_back(h); return runtime.registry.get<T>(h);
}
template<class T> T* Call::config(const Value& v) {
    if(v.null()) return nullptr;
    if(!std::holds_alternative<Value::Object>(v.data)) return pointer<T>(v);
    auto p=std::make_shared<T>(); Codec<T>::read(*this,v,*p); retained.push_back(p); return p.get();
}
template<class T> Handle Call::adopt(std::unique_ptr<T> value,std::function<void(T*)> uninit) {
    auto h=runtime.registry.own<T>(std::move(value),dependencies,std::move(uninit));
    runtime.registry.inspect(h).keep_alive=std::move(retained);runtime.adopted(h);return h;
}
Value generated_call(Call& call,std::string_view name);
Value logging_call(Call&,std::string_view,bool&);
Value advanced_call(Call&,std::string_view,bool&);
Value control_call(Call&,std::string_view,bool&);
Value storage_call(Call&,std::string_view,bool&);
Value manual_call(Call& call,std::string_view name,bool& handled);
Value capabilities();
}
