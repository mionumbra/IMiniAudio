if(name=="ma_data_source_get_data_format") {
ma_format format{};ma_uint32 channels=0,sampleRate=0;ma_channel map[MA_MAX_CHANNELS]{};
auto result=ma_data_source_get_data_format(static_cast<ma_data_source*>(c.polymorphic(c.arg(0),1)),&format,&channels,&sampleRate,map,MA_MAX_CHANNELS);
Value::Array channelMap;if(result==MA_SUCCESS) for(ma_uint32 i=0;i<channels && i<MA_MAX_CHANNELS;++i) channelMap.push_back(map[i]);
return Value::Object{{"result",result},{"format",format},{"channels",channels},{"sampleRate",sampleRate},{"channelMap",std::move(channelMap)}};
}
if(name=="ma_decoder_get_data_format") {
ma_format format{};ma_uint32 channels=0,sampleRate=0;ma_channel map[MA_MAX_CHANNELS]{};
auto result=ma_decoder_get_data_format(c.pointer<ma_decoder>(c.arg(0)),&format,&channels,&sampleRate,map,MA_MAX_CHANNELS);
Value::Array channelMap;if(result==MA_SUCCESS) for(ma_uint32 i=0;i<channels && i<MA_MAX_CHANNELS;++i) channelMap.push_back(map[i]);
return Value::Object{{"result",result},{"format",format},{"channels",channels},{"sampleRate",sampleRate},{"channelMap",std::move(channelMap)}};
}
if(name=="ma_resource_manager_data_buffer_get_data_format") {
ma_format format{};ma_uint32 channels=0,sampleRate=0;ma_channel map[MA_MAX_CHANNELS]{};
auto result=ma_resource_manager_data_buffer_get_data_format(c.pointer<ma_resource_manager_data_buffer>(c.arg(0)),&format,&channels,&sampleRate,map,MA_MAX_CHANNELS);
Value::Array channelMap;if(result==MA_SUCCESS) for(ma_uint32 i=0;i<channels && i<MA_MAX_CHANNELS;++i) channelMap.push_back(map[i]);
return Value::Object{{"result",result},{"format",format},{"channels",channels},{"sampleRate",sampleRate},{"channelMap",std::move(channelMap)}};
}
if(name=="ma_resource_manager_data_source_get_data_format") {
ma_format format{};ma_uint32 channels=0,sampleRate=0;ma_channel map[MA_MAX_CHANNELS]{};
auto result=ma_resource_manager_data_source_get_data_format(c.pointer<ma_resource_manager_data_source>(c.arg(0)),&format,&channels,&sampleRate,map,MA_MAX_CHANNELS);
Value::Array channelMap;if(result==MA_SUCCESS) for(ma_uint32 i=0;i<channels && i<MA_MAX_CHANNELS;++i) channelMap.push_back(map[i]);
return Value::Object{{"result",result},{"format",format},{"channels",channels},{"sampleRate",sampleRate},{"channelMap",std::move(channelMap)}};
}
if(name=="ma_resource_manager_data_stream_get_data_format") {
ma_format format{};ma_uint32 channels=0,sampleRate=0;ma_channel map[MA_MAX_CHANNELS]{};
auto result=ma_resource_manager_data_stream_get_data_format(c.pointer<ma_resource_manager_data_stream>(c.arg(0)),&format,&channels,&sampleRate,map,MA_MAX_CHANNELS);
Value::Array channelMap;if(result==MA_SUCCESS) for(ma_uint32 i=0;i<channels && i<MA_MAX_CHANNELS;++i) channelMap.push_back(map[i]);
return Value::Object{{"result",result},{"format",format},{"channels",channels},{"sampleRate",sampleRate},{"channelMap",std::move(channelMap)}};
}
if(name=="ma_sound_get_data_format") {
ma_format format{};ma_uint32 channels=0,sampleRate=0;ma_channel map[MA_MAX_CHANNELS]{};
auto result=ma_sound_get_data_format(c.pointer<ma_sound>(c.arg(0)),&format,&channels,&sampleRate,map,MA_MAX_CHANNELS);
Value::Array channelMap;if(result==MA_SUCCESS) for(ma_uint32 i=0;i<channels && i<MA_MAX_CHANNELS;++i) channelMap.push_back(map[i]);
return Value::Object{{"result",result},{"format",format},{"channels",channels},{"sampleRate",sampleRate},{"channelMap",std::move(channelMap)}};
}
