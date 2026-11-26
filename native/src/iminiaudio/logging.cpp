#include "runtime.hpp"
#include <cstdio>
#include <cctype>
namespace ima {
// A provider creates va_list inside its own live C variadic call frame.
using VaListProvider = NativeVaListProviderV1;
static std::string format_values(const std::string& format,const Value::Array& values) {
 std::string result;size_t index=0;
 for(size_t i=0;i<format.size();) {
  if(format[i]!='%'){result.push_back(format[i++]);continue;}
  ++i;if(i<format.size() && format[i]=='%'){result.push_back('%');++i;continue;}
  std::string flags;
  while(i<format.size() && std::string("-+ #0").find(format[i])!=std::string::npos)flags.push_back(format[i++]);
  auto width_start=i;while(i<format.size() && std::isdigit(static_cast<unsigned char>(format[i])))++i;
  auto width=format.substr(width_start,i-width_start);if(width.size()>4 || (!width.empty() && std::stoul(width)>4096))throw BindingError("Log field width exceeds 4096");
  std::string precision;if(i<format.size() && format[i]=='.'){precision.push_back(format[i++]);auto start=i;while(i<format.size() && std::isdigit(static_cast<unsigned char>(format[i])))++i;auto digits=format.substr(start,i-start);if(digits.size()>4 || (!digits.empty() && std::stoul(digits)>4096))throw BindingError("Log precision exceeds 4096");precision+=digits;}
  while(i<format.size() && std::string("hljztL").find(format[i])!=std::string::npos)++i;
  if(i>=format.size() || index>=values.size())throw BindingError("Invalid log format or missing argument");char conversion=format[i++];const auto& value=values[index++];std::string spec="%"+flags+width+precision;char output[16384];int size=-1;
  switch(conversion) {
   case 'd':case 'i':spec+="ll";spec.push_back(conversion);size=std::snprintf(output,sizeof(output),spec.c_str(),static_cast<long long>(value.number<std::int64_t>()));break;
   case 'u':case 'o':case 'x':case 'X':spec+="ll";spec.push_back(conversion);size=std::snprintf(output,sizeof(output),spec.c_str(),static_cast<unsigned long long>(value.number<std::uint64_t>()));break;
   case 'f':case 'F':case 'e':case 'E':case 'g':case 'G':case 'a':case 'A':spec.push_back(conversion);size=std::snprintf(output,sizeof(output),spec.c_str(),value.number<double>());break;
   case 'c':spec.push_back(conversion);size=std::snprintf(output,sizeof(output),spec.c_str(),value.number<int>());break;
   case 's':spec.push_back(conversion);size=std::snprintf(output,sizeof(output),spec.c_str(),value.string().c_str());break;
   default:throw BindingError("Log format requires a native va_list provider for this conversion");
  }
  if(size<0 || size>=static_cast<int>(sizeof(output)))throw BindingError("Formatted log field exceeds capacity");result.append(output,size);if(result.size()>60000)throw BindingError("Log message exceeds 60000 bytes");
 }
 if(index!=values.size())throw BindingError("Unused log formatting arguments");return result;
}
Value logging_call(Call& c,std::string_view name,bool& handled) {
 handled=true;
 if(name=="ma_log_postf") {
  auto log=c.pointer<ma_log>(c.arg(0));auto level=c.arg(1).number<ma_uint32>();auto message=format_values(c.arg(2).string(),c.arg(3).array());return ma_log_postf(log,level,"%s",message.c_str());
 }
 if(name=="ma_log_postv") {
  auto log=c.pointer<ma_log>(c.arg(0));auto level=c.arg(1).number<ma_uint32>();auto format=c.text(c.arg(2));auto provider=c.provider<VaListProvider>(c.arg(3));if(!provider)throw BindingError("va_list requires a compiled native provider");
  return provider([&](va_list args){return ma_log_postv(log,level,format,args);});
 }
 handled=false;return {};
}
}
