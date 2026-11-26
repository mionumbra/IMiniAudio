if(name=="ma_channel_map_contains_channel_position") {if(c.args.size()!=3)throw BindingError("Argument count mismatch");
auto v0=c.arg(0).number<ma_uint32>();
if(v0>MA_MAX_CHANNELS)throw BindingError("Channel count exceeds maximum");
auto v1=channel_map(c.arg(1));
auto v2=c.arg(2).number<ma_channel>();
if(!v1.empty() && v1.size()<v0)throw BindingError("Channel map too short");
auto result=ma_channel_map_contains_channel_position(v0,v1.empty()?nullptr:v1.data(),v2);
return result;
}
if(name=="ma_channel_map_copy") {if(c.args.size()!=2)throw BindingError("Argument count mismatch");
std::vector<ma_channel> v0(MA_MAX_CHANNELS);
auto v1=channel_map(c.arg(0));
auto v2=c.arg(1).number<ma_uint32>();
if(v2>MA_MAX_CHANNELS)throw BindingError("Channel count exceeds maximum");
if(!v1.empty() && v1.size()<v2)throw BindingError("Channel map too short");
ma_channel_map_copy(v0.data(),v1.empty()?nullptr:v1.data(),v2);
Value::Array output;for(size_t i=0;i<v2;++i)output.push_back(v0[i]);
return Value::Object{{"channelMap",std::move(output)}};
}
if(name=="ma_channel_map_copy_or_default") {if(c.args.size()!=2)throw BindingError("Argument count mismatch");
std::vector<ma_channel> v0(MA_MAX_CHANNELS);
auto v2=channel_map(c.arg(0));
auto v3=c.arg(1).number<ma_uint32>();
if(v3>MA_MAX_CHANNELS)throw BindingError("Channel count exceeds maximum");
if(!v2.empty() && v2.size()<v3)throw BindingError("Channel map too short");
ma_channel_map_copy_or_default(v0.data(),MA_MAX_CHANNELS,v2.empty()?nullptr:v2.data(),v3);
Value::Array output;for(size_t i=0;i<v3;++i)output.push_back(v0[i]);
return Value::Object{{"channelMap",std::move(output)}};
}
if(name=="ma_channel_map_find_channel_position") {if(c.args.size()!=3)throw BindingError("Argument count mismatch");
auto v0=c.arg(0).number<ma_uint32>();
if(v0>MA_MAX_CHANNELS)throw BindingError("Channel count exceeds maximum");
auto v1=channel_map(c.arg(1));
auto v2=c.arg(2).number<ma_channel>();
ma_uint32 v3=0;
if(!v1.empty() && v1.size()<v0)throw BindingError("Channel map too short");
auto result=ma_channel_map_find_channel_position(v0,v1.empty()?nullptr:v1.data(),v2,&v3);
return Value::Object{{"result",result},{"channelIndex",v3}};
}
if(name=="ma_channel_map_get_channel") {if(c.args.size()!=3)throw BindingError("Argument count mismatch");
auto v0=channel_map(c.arg(0));
auto v1=c.arg(1).number<ma_uint32>();
if(v1>MA_MAX_CHANNELS)throw BindingError("Channel count exceeds maximum");
auto v2=c.arg(2).number<ma_uint32>();
if(!v0.empty() && v0.size()<v1)throw BindingError("Channel map too short");
auto result=ma_channel_map_get_channel(v0.empty()?nullptr:v0.data(),v1,v2);
return result;
}
if(name=="ma_channel_map_init_blank") {if(c.args.size()!=1)throw BindingError("Argument count mismatch");
std::vector<ma_channel> v0(MA_MAX_CHANNELS);
auto v1=c.arg(0).number<ma_uint32>();
if(v1>MA_MAX_CHANNELS)throw BindingError("Channel count exceeds maximum");
ma_channel_map_init_blank(v0.data(),v1);
Value::Array output;for(size_t i=0;i<v1;++i)output.push_back(v0[i]);
return Value::Object{{"channelMap",std::move(output)}};
}
if(name=="ma_channel_map_init_standard") {if(c.args.size()!=2)throw BindingError("Argument count mismatch");
auto v0=c.arg(0).number<ma_standard_channel_map>();
std::vector<ma_channel> v1(MA_MAX_CHANNELS);
auto v3=c.arg(1).number<ma_uint32>();
if(v3>MA_MAX_CHANNELS)throw BindingError("Channel count exceeds maximum");
ma_channel_map_init_standard(v0,v1.data(),MA_MAX_CHANNELS,v3);
Value::Array output;for(size_t i=0;i<v3;++i)output.push_back(v1[i]);
return Value::Object{{"channelMap",std::move(output)}};
}
if(name=="ma_channel_map_is_blank") {if(c.args.size()!=2)throw BindingError("Argument count mismatch");
auto v0=channel_map(c.arg(0));
auto v1=c.arg(1).number<ma_uint32>();
if(v1>MA_MAX_CHANNELS)throw BindingError("Channel count exceeds maximum");
if(!v0.empty() && v0.size()<v1)throw BindingError("Channel map too short");
auto result=ma_channel_map_is_blank(v0.empty()?nullptr:v0.data(),v1);
return result;
}
if(name=="ma_channel_map_is_equal") {if(c.args.size()!=3)throw BindingError("Argument count mismatch");
auto v0=channel_map(c.arg(0));
auto v1=channel_map(c.arg(1));
auto v2=c.arg(2).number<ma_uint32>();
if(v2>MA_MAX_CHANNELS)throw BindingError("Channel count exceeds maximum");
if(!v0.empty() && v0.size()<v2)throw BindingError("Channel map too short");
if(!v1.empty() && v1.size()<v2)throw BindingError("Channel map too short");
auto result=ma_channel_map_is_equal(v0.empty()?nullptr:v0.data(),v1.empty()?nullptr:v1.data(),v2);
return result;
}
if(name=="ma_channel_map_is_valid") {if(c.args.size()!=2)throw BindingError("Argument count mismatch");
auto v0=channel_map(c.arg(0));
auto v1=c.arg(1).number<ma_uint32>();
if(v1>MA_MAX_CHANNELS)throw BindingError("Channel count exceeds maximum");
if(!v0.empty() && v0.size()<v1)throw BindingError("Channel map too short");
auto result=ma_channel_map_is_valid(v0.empty()?nullptr:v0.data(),v1);
return result;
}
if(name=="ma_channel_map_to_string") {if(c.args.size()!=2)throw BindingError("Argument count mismatch");
auto v0=channel_map(c.arg(0));
auto v1=c.arg(1).number<ma_uint32>();
if(v1>MA_MAX_CHANNELS)throw BindingError("Channel count exceeds maximum");
char v2[2048]{};
if(!v0.empty() && v0.size()<v1)throw BindingError("Channel map too short");
auto result=ma_channel_map_to_string(v0.empty()?nullptr:v0.data(),v1,v2,2048);
return Value::Object{{"result",result},{"text",v2}};
}
