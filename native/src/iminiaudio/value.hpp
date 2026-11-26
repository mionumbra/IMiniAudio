#pragma once
#include "foundation.hpp"
#include <cmath>
#include <map>
#include <variant>
namespace ima {
struct Value {
    using Array = std::vector<Value>;
    using Object = std::map<std::string, Value, std::less<>>;
    std::variant<std::monostate, bool, std::int64_t, std::uint64_t, double, std::string, Array, Object> data;
    Value() = default;
    Value(bool x):data(x){}
    template<class T, std::enable_if_t<std::is_enum_v<T>,int> = 0>
    Value(T x):Value(static_cast<std::underlying_type_t<T>>(x)){}
    template<class T, std::enable_if_t<std::is_integral_v<T> && !std::is_same_v<T,bool>,int> = 0>
    Value(T x) { if constexpr(std::is_signed_v<T>) data=static_cast<std::int64_t>(x); else data=static_cast<std::uint64_t>(x); }
    template<class T, std::enable_if_t<std::is_floating_point_v<T>,int> = 0> Value(T x):data(static_cast<double>(x)){}
    Value(const char* x):data(std::string(x ? x : "")){}
    Value(std::string x):data(std::move(x)){}
    Value(Array x):data(std::move(x)){}
    Value(Object x):data(std::move(x)){}
    bool empty() const { return std::holds_alternative<std::monostate>(data); }
    const Array& array() const { if(auto p=std::get_if<Array>(&data)) return *p; throw BindingError("Expected an array"); }
    const Object& object() const { if(auto p=std::get_if<Object>(&data)) return *p; throw BindingError("Expected a struct"); }
    const std::string& string() const { if(auto p=std::get_if<std::string>(&data)) return *p; throw BindingError("Expected a string"); }
    const Value& at(std::string_view key) const { const auto& o=object(); auto it=o.find(key); if(it==o.end()) throw BindingError("Missing field: "+std::string(key)); return it->second; }
    const Value& at(std::size_t i) const { const auto& a=array(); if(i>=a.size()) throw BindingError("Missing argument"); return a[i]; }
    template<class T> T number() const {
        static_assert(std::is_arithmetic_v<T> || std::is_enum_v<T>);
        if constexpr(std::is_enum_v<T>) return static_cast<T>(number<std::underlying_type_t<T>>());
        else {
        if constexpr(std::is_integral_v<T> && std::is_unsigned_v<T> && !std::is_same_v<T,bool>) {
            if(auto object=std::get_if<Object>(&data)) {
                auto item=object->find("__imaUint64");
                if(object->size()!=1 || item==object->end() || item->second.array().size()!=2)throw BindingError("Expected an unsigned integer or ima_uint64 value");
                const auto& words=item->second.array();auto bits=(static_cast<std::uint64_t>(words[0].number<std::uint32_t>())<<32)|words[1].number<std::uint32_t>();
                return Value(bits).number<T>();
            }
        }
        return std::visit([](const auto& x)->T {
            using U=std::decay_t<decltype(x)>;
            if constexpr(!std::is_arithmetic_v<U>) throw BindingError("Expected a number");
            else if constexpr(std::is_integral_v<T> && std::is_integral_v<U>) {
                if constexpr(std::is_signed_v<U> == std::is_signed_v<T>) {
                    if constexpr(sizeof(U)>sizeof(T)) if(x<std::numeric_limits<T>::lowest() || x>std::numeric_limits<T>::max()) throw BindingError("Numeric argument out of range");
                } else if constexpr(std::is_signed_v<U>) {
                    if(x<0 || static_cast<std::uint64_t>(x)>static_cast<std::uint64_t>(std::numeric_limits<T>::max())) throw BindingError("Numeric argument out of range");
                } else {
                    if(static_cast<std::uint64_t>(x)>static_cast<std::uint64_t>(std::numeric_limits<T>::max())) throw BindingError("Numeric argument out of range");
                }
                if constexpr(std::is_same_v<T,bool>) if(x!=0 && x!=1) throw BindingError("Boolean must be zero or one");
                return static_cast<T>(x);
            } else {
                auto v=static_cast<long double>(x);
                if(!std::isfinite(v)) throw BindingError("Non-finite numeric argument");
                if constexpr(std::is_integral_v<T>) {
                    if(std::trunc(v)!=v) throw BindingError("Expected an integer");
                    // Strict upper boundary also works where MSVC long double equals double.
                    auto upper=std::ldexp(1.0L,std::numeric_limits<T>::digits);
                    auto lower=std::is_signed_v<T> ? -upper : 0.0L;
                    if constexpr(std::is_same_v<T,bool>) {if(v!=0 && v!=1) throw BindingError("Boolean must be zero or one");}
                    else if(v<lower || v>=upper) throw BindingError("Numeric argument out of range");
                } else if(v<-std::numeric_limits<T>::max() || v>std::numeric_limits<T>::max()) throw BindingError("Numeric argument out of range");
                return static_cast<T>(v);
            }
        },data);
        }
    }
    bool null() const { return empty() || (std::holds_alternative<std::uint64_t>(data) && std::get<std::uint64_t>(data)==0) || (std::holds_alternative<std::int64_t>(data) && std::get<std::int64_t>(data)==0) || (std::holds_alternative<double>(data) && std::get<double>(data)==0); }
};
inline Value status(int result, std::string key, Value output) { return Value::Object{{"result",result},{std::move(key),std::move(output)}}; }
}
