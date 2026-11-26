#include "IMiniAudio_native.h"
#include "iminiaudio/runtime.hpp"
#include <limits>
namespace {
ima::Runtime& runtime() { static ima::Runtime instance; return instance; }
ima::Value decode(const gm::wire::GMValue& input,unsigned depth=0) {
    if(depth>32) throw ima::BindingError("Argument nesting exceeds 32");
    using K=gm::wire::GMKind;
    switch(input.kind()) {
    case K::Undefined:return {};
    case K::Bool:return input.as<bool>();
    case K::Int8:return input.as<std::int8_t>();
    case K::UInt8:return input.as<std::uint8_t>();
    case K::Int16:return input.as<std::int16_t>();
    case K::UInt16:return input.as<std::uint16_t>();
    case K::Int32:return input.as<std::int32_t>();
    case K::UInt32:return input.as<std::uint32_t>();
    case K::UInt64:{auto x=input.as<std::uint64_t>();return (x>>63)?ima::Value(static_cast<std::int64_t>(x)):ima::Value(x);}
    case K::Float:return input.as<float>();
    case K::Double:return input.as<double>();
    case K::String:{auto s=input.as<std::string_view>();return std::string(s.data(),s.size());}
    case K::Array:{ima::Value::Array array;for(auto x:gm::wire::GMArrayView(input)) array.push_back(decode(x,depth+1));return array;}
    case K::Struct:{ima::Value::Object object;for(auto item:gm::wire::GMObjectView(input)) object.emplace(std::string(item.first.data(),item.first.size()),decode(item.second,depth+1));return object;}
    default:throw ima::BindingError("Unsupported GML value; use buffers and managed handles");
    }
}
gm::wire::DataStream encode(const ima::Value& value,unsigned depth=0) {
    if(depth>32) throw ima::BindingError("Return nesting exceeds 32");
    gm::wire::DataStream result;
    std::visit([&](const auto& item) {
        using T=std::decay_t<decltype(item)>;
        if constexpr(std::is_same_v<T,std::monostate>) result<<std::optional<bool>{};
        else if constexpr(std::is_same_v<T,ima::Value::Array>) {
            if(item.size()>65535) throw ima::BindingError("Return array exceeds wire limit");
            gm::wire::ArrayStream array;for(const auto& x:item) array<<encode(x,depth+1);result<<array;
        } else if constexpr(std::is_same_v<T,ima::Value::Object>) {
            if(item.size()>65535) throw ima::BindingError("Return struct exceeds wire limit");
            gm::wire::StructStream object;for(const auto& x:item) object.addKeyValue(x.first,encode(x.second,depth+1));result<<object;
        } else if constexpr(std::is_same_v<T,std::int64_t>) {
            if(item>=INT32_MIN && item<=INT32_MAX) result<<static_cast<std::int32_t>(item);else result<<static_cast<std::uint64_t>(item);
        } else if constexpr(std::is_same_v<T,std::uint64_t>) {
            if(item>INT64_MAX)result<<encode(ima::Value::Object{{"__imaUint64",ima::Value::Array{static_cast<std::uint32_t>(item>>32),static_cast<std::uint32_t>(item)}}},depth+1);
            else result<<item;
        } else result<<item;
    },value.data);
    return result;
}
}
gm::wire::DataStream ima_native_call(std::string_view name,const gm::wire::GMValue& args,gm::wire::GMBuffer buffer,std::uint32_t capacity) {
    try {
        if(capacity<1024 || capacity>1048576) throw ima::BindingError("Invalid return capacity");
        auto envelope=decode(args); const auto& values=envelope.at("values"); std::vector<ima::Buffer> views;
        for(const auto& part:envelope.at("segments").array()) {
            auto offset=part.at(0).number<std::size_t>(); auto size=part.at(1).number<std::size_t>();
            if(offset>buffer.length() || size>buffer.length()-offset) throw ima::BindingError("Invalid transport segment");
            views.push_back({static_cast<std::byte*>(buffer.data())+offset,size});
        }
        auto output=runtime().invoke(name,values.array(),views);
        auto encoded=encode(ima::Value::Object{{"ok",true},{"value",std::move(output)}});
        if(encoded.getLength()>capacity) throw ima::BindingError("Return buffer capacity exceeded; use paged queries");
        return encoded;
    } catch(const std::exception& error) {
        auto message=std::string(error.what()).substr(0,600);
        return encode(ima::Value::Object{{"ok",false},{"error",ima::Value::Object{{"kind","binding"},{"message",std::move(message)}}}});
    } catch(...) {return encode(ima::Value::Object{{"ok",false},{"error",ima::Value::Object{{"kind","native"},{"message","Unknown native exception"}}}});}
}
void ima_native_shutdown() { try{runtime().shutdown();}catch(...){} }

std::int32_t ima_native_copy(gm::wire::GMBuffer source,gm::wire::GMBuffer destination,std::uint32_t sourceOffset,std::uint32_t destinationOffset,std::uint32_t bytes) {
    if(sourceOffset>source.length() || bytes>source.length()-sourceOffset || destinationOffset>destination.length() || bytes>destination.length()-destinationOffset) return MA_OUT_OF_RANGE;
    if(bytes)std::memmove(static_cast<std::byte*>(destination.data())+destinationOffset,static_cast<const std::byte*>(source.data())+sourceOffset,bytes);
    return MA_SUCCESS;
}

void ima_native_platform_state(std::uint32_t flags) noexcept { try { runtime().lifecycle(flags); } catch(...) {} }
