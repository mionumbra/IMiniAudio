#pragma once
#include "value.hpp"
#include "miniaudio.h"
#include <any>
#include <cstdarg>
#include <mutex>
namespace ima {
// Compiled into the extension. Each entry stores its exact native C++ type.
// Providers and callback state must remain valid until all dependent handles are released.
using NativeVaListProviderV1 = std::function<ma_result(const std::function<ma_result(va_list)>&)>;
struct NativeProviderV1 {
    static constexpr std::uint32_t ABI_VERSION=1;
    std::uint32_t abiVersion=ABI_VERSION;
    std::string name;
    std::map<std::string,std::any,std::less<>> entries;
};
inline std::map<std::string,std::shared_ptr<const NativeProviderV1>,std::less<>>& providers() {
    static std::map<std::string,std::shared_ptr<const NativeProviderV1>,std::less<>> table;return table;
}
inline std::mutex& provider_mutex() {static std::mutex mutex;return mutex;}
inline void register_native_provider(std::shared_ptr<const NativeProviderV1> provider) {
    if(!provider || provider->abiVersion!=1 || provider->name.empty()) throw BindingError("Invalid native provider ABI or name");
    std::lock_guard<std::mutex> lock(provider_mutex());
    if(!providers().emplace(provider->name,std::move(provider)).second) throw BindingError("Duplicate native provider name");
}
// Configuration factories can copy provider pointers into nested native records.
// Recover their public identity without exposing addresses or losing exact types.
template<class T> Value describe_native_provider(T pointer) {
    if(!pointer) return {};
    std::lock_guard<std::mutex> lock(provider_mutex());
    for(const auto& provider:providers()) for(const auto& entry:provider.second->entries) {
        auto typed=std::any_cast<T>(&entry.second);
        if(typed && *typed==pointer) return Value::Object{{"provider",provider.first},{"entry",entry.first}};
    }
    return {};
}
template<class T> T resolve_native_provider(const Value& value,std::vector<std::shared_ptr<void>>& retained) {
    if(value.null()) return T{};
    std::lock_guard<std::mutex> lock(provider_mutex());
    auto it=providers().find(value.at("provider").string());
    if(it==providers().end()) throw BindingError("Unknown compiled native provider");
    auto entry=it->second->entries.find(value.at("entry").string());
    if(entry==it->second->entries.end()) throw BindingError("Unknown provider entry");
    auto typed=std::any_cast<T>(&entry->second);
    if(!typed) throw BindingError("Native provider entry type mismatch");
    retained.push_back(std::const_pointer_cast<NativeProviderV1>(it->second));return *typed;
}
}
