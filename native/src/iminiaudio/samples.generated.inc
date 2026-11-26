if(name=="ma_apply_volume_factor_f32") {if(c.args.size()!=3)throw BindingError("Argument count mismatch");
auto v1=c.arg(1).number<ma_uint64>();
auto v2=c.arg(2).number<float>();
auto v0=pcm(c,c.arg(0),v1,ma_format_f32,1);
ma_apply_volume_factor_f32(reinterpret_cast<float *>(v0.data),v1,v2);return {};
}
if(name=="ma_apply_volume_factor_pcm_frames") {if(c.args.size()!=5)throw BindingError("Argument count mismatch");
auto v1=c.arg(1).number<ma_uint64>();
auto v2=c.arg(2).number<ma_format>();
auto v3=c.arg(3).number<ma_uint32>();
auto v4=c.arg(4).number<float>();
auto v0=pcm(c,c.arg(0),v1,v2,v3);
ma_apply_volume_factor_pcm_frames(reinterpret_cast<void *>(v0.data),v1,v2,v3,v4);return {};
}
if(name=="ma_apply_volume_factor_pcm_frames_f32") {if(c.args.size()!=4)throw BindingError("Argument count mismatch");
auto v1=c.arg(1).number<ma_uint64>();
auto v2=c.arg(2).number<ma_uint32>();
auto v3=c.arg(3).number<float>();
auto v0=pcm(c,c.arg(0),v1,ma_format_f32,v2);
ma_apply_volume_factor_pcm_frames_f32(reinterpret_cast<float *>(v0.data),v1,v2,v3);return {};
}
if(name=="ma_apply_volume_factor_pcm_frames_s16") {if(c.args.size()!=4)throw BindingError("Argument count mismatch");
auto v1=c.arg(1).number<ma_uint64>();
auto v2=c.arg(2).number<ma_uint32>();
auto v3=c.arg(3).number<float>();
auto v0=pcm(c,c.arg(0),v1,ma_format_s16,v2);
ma_apply_volume_factor_pcm_frames_s16(reinterpret_cast<ma_int16 *>(v0.data),v1,v2,v3);return {};
}
if(name=="ma_apply_volume_factor_pcm_frames_s24") {if(c.args.size()!=4)throw BindingError("Argument count mismatch");
auto v1=c.arg(1).number<ma_uint64>();
auto v2=c.arg(2).number<ma_uint32>();
auto v3=c.arg(3).number<float>();
auto v0=pcm(c,c.arg(0),v1,ma_format_s24,v2);
ma_apply_volume_factor_pcm_frames_s24(reinterpret_cast<void *>(v0.data),v1,v2,v3);return {};
}
if(name=="ma_apply_volume_factor_pcm_frames_s32") {if(c.args.size()!=4)throw BindingError("Argument count mismatch");
auto v1=c.arg(1).number<ma_uint64>();
auto v2=c.arg(2).number<ma_uint32>();
auto v3=c.arg(3).number<float>();
auto v0=pcm(c,c.arg(0),v1,ma_format_s32,v2);
ma_apply_volume_factor_pcm_frames_s32(reinterpret_cast<ma_int32 *>(v0.data),v1,v2,v3);return {};
}
if(name=="ma_apply_volume_factor_pcm_frames_u8") {if(c.args.size()!=4)throw BindingError("Argument count mismatch");
auto v1=c.arg(1).number<ma_uint64>();
auto v2=c.arg(2).number<ma_uint32>();
auto v3=c.arg(3).number<float>();
auto v0=pcm(c,c.arg(0),v1,ma_format_u8,v2);
ma_apply_volume_factor_pcm_frames_u8(reinterpret_cast<ma_uint8 *>(v0.data),v1,v2,v3);return {};
}
if(name=="ma_apply_volume_factor_s16") {if(c.args.size()!=3)throw BindingError("Argument count mismatch");
auto v1=c.arg(1).number<ma_uint64>();
auto v2=c.arg(2).number<float>();
auto v0=pcm(c,c.arg(0),v1,ma_format_s16,1);
ma_apply_volume_factor_s16(reinterpret_cast<ma_int16 *>(v0.data),v1,v2);return {};
}
if(name=="ma_apply_volume_factor_s24") {if(c.args.size()!=3)throw BindingError("Argument count mismatch");
auto v1=c.arg(1).number<ma_uint64>();
auto v2=c.arg(2).number<float>();
auto v0=pcm(c,c.arg(0),v1,ma_format_s24,1);
ma_apply_volume_factor_s24(reinterpret_cast<void *>(v0.data),v1,v2);return {};
}
if(name=="ma_apply_volume_factor_s32") {if(c.args.size()!=3)throw BindingError("Argument count mismatch");
auto v1=c.arg(1).number<ma_uint64>();
auto v2=c.arg(2).number<float>();
auto v0=pcm(c,c.arg(0),v1,ma_format_s32,1);
ma_apply_volume_factor_s32(reinterpret_cast<ma_int32 *>(v0.data),v1,v2);return {};
}
if(name=="ma_apply_volume_factor_u8") {if(c.args.size()!=3)throw BindingError("Argument count mismatch");
auto v1=c.arg(1).number<ma_uint64>();
auto v2=c.arg(2).number<float>();
auto v0=pcm(c,c.arg(0),v1,ma_format_u8,1);
ma_apply_volume_factor_u8(reinterpret_cast<ma_uint8 *>(v0.data),v1,v2);return {};
}
if(name=="ma_blend_f32") {if(c.args.size()!=5)throw BindingError("Argument count mismatch");
auto v3=c.arg(3).number<float>();
auto v4=c.arg(4).number<ma_uint32>();
auto v0=pcm(c,c.arg(0),v4,ma_format_f32,1);
auto v1=pcm(c,c.arg(1),v4,ma_format_f32,1);
auto v2=pcm(c,c.arg(2),v4,ma_format_f32,1);
ma_blend_f32(reinterpret_cast<float *>(v0.data),reinterpret_cast<float *>(v1.data),reinterpret_cast<float *>(v2.data),v3,v4);return {};
}
if(name=="ma_clip_pcm_frames") {if(c.args.size()!=5)throw BindingError("Argument count mismatch");
auto v2=c.arg(2).number<ma_uint64>();
auto v3=c.arg(3).number<ma_format>();
auto v4=c.arg(4).number<ma_uint32>();
auto v0=pcm(c,c.arg(0),v2,v3,v4);
auto v1=pcm(c,c.arg(1),v2,v3,v4);
ma_clip_pcm_frames(reinterpret_cast<void *>(v0.data),reinterpret_cast<const void *>(v1.data),v2,v3,v4);return {};
}
if(name=="ma_clip_samples_f32") {if(c.args.size()!=3)throw BindingError("Argument count mismatch");
auto v2=c.arg(2).number<ma_uint64>();
auto v0=pcm(c,c.arg(0),v2,ma_format_f32,1);
auto v1=c.buffer(c.arg(1),checked_bytes(v2,1,4));if(reinterpret_cast<std::uintptr_t>(v1.data)%4)throw BindingError("Unaligned sample input");
ma_clip_samples_f32(reinterpret_cast<float *>(v0.data),reinterpret_cast<const float *>(v1.data),v2);return {};
}
if(name=="ma_clip_samples_s16") {if(c.args.size()!=3)throw BindingError("Argument count mismatch");
auto v2=c.arg(2).number<ma_uint64>();
auto v0=pcm(c,c.arg(0),v2,ma_format_s16,1);
auto v1=c.buffer(c.arg(1),checked_bytes(v2,1,4));if(reinterpret_cast<std::uintptr_t>(v1.data)%4)throw BindingError("Unaligned sample input");
ma_clip_samples_s16(reinterpret_cast<ma_int16 *>(v0.data),reinterpret_cast<const ma_int32 *>(v1.data),v2);return {};
}
if(name=="ma_clip_samples_s24") {if(c.args.size()!=3)throw BindingError("Argument count mismatch");
auto v2=c.arg(2).number<ma_uint64>();
auto v0=pcm(c,c.arg(0),v2,ma_format_s24,1);
auto v1=c.buffer(c.arg(1),checked_bytes(v2,1,8));if(reinterpret_cast<std::uintptr_t>(v1.data)%8)throw BindingError("Unaligned sample input");
ma_clip_samples_s24(reinterpret_cast<ma_uint8 *>(v0.data),reinterpret_cast<const ma_int64 *>(v1.data),v2);return {};
}
if(name=="ma_clip_samples_s32") {if(c.args.size()!=3)throw BindingError("Argument count mismatch");
auto v2=c.arg(2).number<ma_uint64>();
auto v0=pcm(c,c.arg(0),v2,ma_format_s32,1);
auto v1=c.buffer(c.arg(1),checked_bytes(v2,1,8));if(reinterpret_cast<std::uintptr_t>(v1.data)%8)throw BindingError("Unaligned sample input");
ma_clip_samples_s32(reinterpret_cast<ma_int32 *>(v0.data),reinterpret_cast<const ma_int64 *>(v1.data),v2);return {};
}
if(name=="ma_clip_samples_u8") {if(c.args.size()!=3)throw BindingError("Argument count mismatch");
auto v2=c.arg(2).number<ma_uint64>();
auto v0=pcm(c,c.arg(0),v2,ma_format_u8,1);
auto v1=c.buffer(c.arg(1),checked_bytes(v2,1,2));if(reinterpret_cast<std::uintptr_t>(v1.data)%2)throw BindingError("Unaligned sample input");
ma_clip_samples_u8(reinterpret_cast<ma_uint8 *>(v0.data),reinterpret_cast<const ma_int16 *>(v1.data),v2);return {};
}
if(name=="ma_convert_frames") {if(c.args.size()!=10)throw BindingError("Argument count mismatch");
auto v1=c.arg(1).number<ma_uint64>();
auto v2=c.arg(2).number<ma_format>();
auto v3=c.arg(3).number<ma_uint32>();
auto v4=c.arg(4).number<ma_uint32>();
auto v6=c.arg(6).number<ma_uint64>();
auto v7=c.arg(7).number<ma_format>();
auto v8=c.arg(8).number<ma_uint32>();
auto v9=c.arg(9).number<ma_uint32>();
auto v0=pcm(c,c.arg(0),v1,v2,v3);
auto v5=pcm(c,c.arg(5),v6,v7,v8);
return ma_convert_frames(reinterpret_cast<void *>(v0.data),v1,v2,v3,v4,reinterpret_cast<const void *>(v5.data),v6,v7,v8,v9);
}
if(name=="ma_convert_frames_ex") {if(c.args.size()!=5)throw BindingError("Argument count mismatch");
auto v1=c.arg(1).number<ma_uint64>();
auto v3=c.arg(3).number<ma_uint64>();
auto v4=c.config<ma_data_converter_config>(c.arg(4));if(!v4)throw BindingError("Converter config required");
auto v0=pcm(c,c.arg(0),v1,v4->formatOut,v4->channelsOut);
auto v2=pcm(c,c.arg(2),v3,v4->formatIn,v4->channelsIn);
return ma_convert_frames_ex(reinterpret_cast<void *>(v0.data),v1,reinterpret_cast<const void *>(v2.data),v3,v4);
}
if(name=="ma_convert_pcm_frames_format") {if(c.args.size()!=7)throw BindingError("Argument count mismatch");
auto v1=c.arg(1).number<ma_format>();
auto v3=c.arg(3).number<ma_format>();
auto v4=c.arg(4).number<ma_uint64>();
auto v5=c.arg(5).number<ma_uint32>();
auto v6=c.arg(6).number<ma_dither_mode>();
auto v0=pcm(c,c.arg(0),v4,v1,v5);
auto v2=pcm(c,c.arg(2),v4,v3,v5);
ma_convert_pcm_frames_format(reinterpret_cast<void *>(v0.data),v1,reinterpret_cast<const void *>(v2.data),v3,v4,v5,v6);return {};
}
if(name=="ma_copy_and_apply_volume_and_clip_pcm_frames") {if(c.args.size()!=6)throw BindingError("Argument count mismatch");
auto v2=c.arg(2).number<ma_uint64>();
auto v3=c.arg(3).number<ma_format>();
auto v4=c.arg(4).number<ma_uint32>();
auto v5=c.arg(5).number<float>();
auto v0=pcm(c,c.arg(0),v2,v3,v4);
auto v1=pcm(c,c.arg(1),v2,v3,v4);
ma_copy_and_apply_volume_and_clip_pcm_frames(reinterpret_cast<void *>(v0.data),reinterpret_cast<const void *>(v1.data),v2,v3,v4,v5);return {};
}
if(name=="ma_copy_and_apply_volume_and_clip_samples_f32") {if(c.args.size()!=4)throw BindingError("Argument count mismatch");
auto v2=c.arg(2).number<ma_uint64>();
auto v3=c.arg(3).number<float>();
auto v0=pcm(c,c.arg(0),v2,ma_format_f32,1);
auto v1=c.buffer(c.arg(1),checked_bytes(v2,1,4));if(reinterpret_cast<std::uintptr_t>(v1.data)%4)throw BindingError("Unaligned sample input");
ma_copy_and_apply_volume_and_clip_samples_f32(reinterpret_cast<float *>(v0.data),reinterpret_cast<const float *>(v1.data),v2,v3);return {};
}
if(name=="ma_copy_and_apply_volume_and_clip_samples_s16") {if(c.args.size()!=4)throw BindingError("Argument count mismatch");
auto v2=c.arg(2).number<ma_uint64>();
auto v3=c.arg(3).number<float>();
auto v0=pcm(c,c.arg(0),v2,ma_format_s16,1);
auto v1=c.buffer(c.arg(1),checked_bytes(v2,1,4));if(reinterpret_cast<std::uintptr_t>(v1.data)%4)throw BindingError("Unaligned sample input");
ma_copy_and_apply_volume_and_clip_samples_s16(reinterpret_cast<ma_int16 *>(v0.data),reinterpret_cast<const ma_int32 *>(v1.data),v2,v3);return {};
}
if(name=="ma_copy_and_apply_volume_and_clip_samples_s24") {if(c.args.size()!=4)throw BindingError("Argument count mismatch");
auto v2=c.arg(2).number<ma_uint64>();
auto v3=c.arg(3).number<float>();
auto v0=pcm(c,c.arg(0),v2,ma_format_s24,1);
auto v1=c.buffer(c.arg(1),checked_bytes(v2,1,8));if(reinterpret_cast<std::uintptr_t>(v1.data)%8)throw BindingError("Unaligned sample input");
ma_copy_and_apply_volume_and_clip_samples_s24(reinterpret_cast<ma_uint8 *>(v0.data),reinterpret_cast<const ma_int64 *>(v1.data),v2,v3);return {};
}
if(name=="ma_copy_and_apply_volume_and_clip_samples_s32") {if(c.args.size()!=4)throw BindingError("Argument count mismatch");
auto v2=c.arg(2).number<ma_uint64>();
auto v3=c.arg(3).number<float>();
auto v0=pcm(c,c.arg(0),v2,ma_format_s32,1);
auto v1=c.buffer(c.arg(1),checked_bytes(v2,1,8));if(reinterpret_cast<std::uintptr_t>(v1.data)%8)throw BindingError("Unaligned sample input");
ma_copy_and_apply_volume_and_clip_samples_s32(reinterpret_cast<ma_int32 *>(v0.data),reinterpret_cast<const ma_int64 *>(v1.data),v2,v3);return {};
}
if(name=="ma_copy_and_apply_volume_and_clip_samples_u8") {if(c.args.size()!=4)throw BindingError("Argument count mismatch");
auto v2=c.arg(2).number<ma_uint64>();
auto v3=c.arg(3).number<float>();
auto v0=pcm(c,c.arg(0),v2,ma_format_u8,1);
auto v1=c.buffer(c.arg(1),checked_bytes(v2,1,2));if(reinterpret_cast<std::uintptr_t>(v1.data)%2)throw BindingError("Unaligned sample input");
ma_copy_and_apply_volume_and_clip_samples_u8(reinterpret_cast<ma_uint8 *>(v0.data),reinterpret_cast<const ma_int16 *>(v1.data),v2,v3);return {};
}
if(name=="ma_copy_and_apply_volume_factor_f32") {if(c.args.size()!=4)throw BindingError("Argument count mismatch");
auto v2=c.arg(2).number<ma_uint64>();
auto v3=c.arg(3).number<float>();
auto v0=pcm(c,c.arg(0),v2,ma_format_f32,1);
auto v1=pcm(c,c.arg(1),v2,ma_format_f32,1);
ma_copy_and_apply_volume_factor_f32(reinterpret_cast<float *>(v0.data),reinterpret_cast<const float *>(v1.data),v2,v3);return {};
}
if(name=="ma_copy_and_apply_volume_factor_pcm_frames") {if(c.args.size()!=6)throw BindingError("Argument count mismatch");
auto v2=c.arg(2).number<ma_uint64>();
auto v3=c.arg(3).number<ma_format>();
auto v4=c.arg(4).number<ma_uint32>();
auto v5=c.arg(5).number<float>();
auto v0=pcm(c,c.arg(0),v2,v3,v4);
auto v1=pcm(c,c.arg(1),v2,v3,v4);
ma_copy_and_apply_volume_factor_pcm_frames(reinterpret_cast<void *>(v0.data),reinterpret_cast<const void *>(v1.data),v2,v3,v4,v5);return {};
}
if(name=="ma_copy_and_apply_volume_factor_pcm_frames_f32") {if(c.args.size()!=5)throw BindingError("Argument count mismatch");
auto v2=c.arg(2).number<ma_uint64>();
auto v3=c.arg(3).number<ma_uint32>();
auto v4=c.arg(4).number<float>();
auto v0=pcm(c,c.arg(0),v2,ma_format_f32,v3);
auto v1=pcm(c,c.arg(1),v2,ma_format_f32,v3);
ma_copy_and_apply_volume_factor_pcm_frames_f32(reinterpret_cast<float *>(v0.data),reinterpret_cast<const float *>(v1.data),v2,v3,v4);return {};
}
if(name=="ma_copy_and_apply_volume_factor_pcm_frames_s16") {if(c.args.size()!=5)throw BindingError("Argument count mismatch");
auto v2=c.arg(2).number<ma_uint64>();
auto v3=c.arg(3).number<ma_uint32>();
auto v4=c.arg(4).number<float>();
auto v0=pcm(c,c.arg(0),v2,ma_format_s16,v3);
auto v1=pcm(c,c.arg(1),v2,ma_format_s16,v3);
ma_copy_and_apply_volume_factor_pcm_frames_s16(reinterpret_cast<ma_int16 *>(v0.data),reinterpret_cast<const ma_int16 *>(v1.data),v2,v3,v4);return {};
}
if(name=="ma_copy_and_apply_volume_factor_pcm_frames_s24") {if(c.args.size()!=5)throw BindingError("Argument count mismatch");
auto v2=c.arg(2).number<ma_uint64>();
auto v3=c.arg(3).number<ma_uint32>();
auto v4=c.arg(4).number<float>();
auto v0=pcm(c,c.arg(0),v2,ma_format_s24,v3);
auto v1=pcm(c,c.arg(1),v2,ma_format_s24,v3);
ma_copy_and_apply_volume_factor_pcm_frames_s24(reinterpret_cast<void *>(v0.data),reinterpret_cast<const void *>(v1.data),v2,v3,v4);return {};
}
if(name=="ma_copy_and_apply_volume_factor_pcm_frames_s32") {if(c.args.size()!=5)throw BindingError("Argument count mismatch");
auto v2=c.arg(2).number<ma_uint64>();
auto v3=c.arg(3).number<ma_uint32>();
auto v4=c.arg(4).number<float>();
auto v0=pcm(c,c.arg(0),v2,ma_format_s32,v3);
auto v1=pcm(c,c.arg(1),v2,ma_format_s32,v3);
ma_copy_and_apply_volume_factor_pcm_frames_s32(reinterpret_cast<ma_int32 *>(v0.data),reinterpret_cast<const ma_int32 *>(v1.data),v2,v3,v4);return {};
}
if(name=="ma_copy_and_apply_volume_factor_pcm_frames_u8") {if(c.args.size()!=5)throw BindingError("Argument count mismatch");
auto v2=c.arg(2).number<ma_uint64>();
auto v3=c.arg(3).number<ma_uint32>();
auto v4=c.arg(4).number<float>();
auto v0=pcm(c,c.arg(0),v2,ma_format_u8,v3);
auto v1=pcm(c,c.arg(1),v2,ma_format_u8,v3);
ma_copy_and_apply_volume_factor_pcm_frames_u8(reinterpret_cast<ma_uint8 *>(v0.data),reinterpret_cast<const ma_uint8 *>(v1.data),v2,v3,v4);return {};
}
if(name=="ma_copy_and_apply_volume_factor_per_channel_f32") {if(c.args.size()!=5)throw BindingError("Argument count mismatch");
auto v2=c.arg(2).number<ma_uint64>();
auto v3=c.arg(3).number<ma_uint32>();
auto v0=pcm(c,c.arg(0),v2,ma_format_f32,v3);
auto v1=pcm(c,c.arg(1),v2,ma_format_f32,v3);
auto v4=pcm(c,c.arg(4),v3,ma_format_f32,1);
ma_copy_and_apply_volume_factor_per_channel_f32(reinterpret_cast<float *>(v0.data),reinterpret_cast<const float *>(v1.data),v2,v3,reinterpret_cast<float *>(v4.data));return {};
}
if(name=="ma_copy_and_apply_volume_factor_s16") {if(c.args.size()!=4)throw BindingError("Argument count mismatch");
auto v2=c.arg(2).number<ma_uint64>();
auto v3=c.arg(3).number<float>();
auto v0=pcm(c,c.arg(0),v2,ma_format_s16,1);
auto v1=pcm(c,c.arg(1),v2,ma_format_s16,1);
ma_copy_and_apply_volume_factor_s16(reinterpret_cast<ma_int16 *>(v0.data),reinterpret_cast<const ma_int16 *>(v1.data),v2,v3);return {};
}
if(name=="ma_copy_and_apply_volume_factor_s24") {if(c.args.size()!=4)throw BindingError("Argument count mismatch");
auto v2=c.arg(2).number<ma_uint64>();
auto v3=c.arg(3).number<float>();
auto v0=pcm(c,c.arg(0),v2,ma_format_s24,1);
auto v1=pcm(c,c.arg(1),v2,ma_format_s24,1);
ma_copy_and_apply_volume_factor_s24(reinterpret_cast<void *>(v0.data),reinterpret_cast<const void *>(v1.data),v2,v3);return {};
}
if(name=="ma_copy_and_apply_volume_factor_s32") {if(c.args.size()!=4)throw BindingError("Argument count mismatch");
auto v2=c.arg(2).number<ma_uint64>();
auto v3=c.arg(3).number<float>();
auto v0=pcm(c,c.arg(0),v2,ma_format_s32,1);
auto v1=pcm(c,c.arg(1),v2,ma_format_s32,1);
ma_copy_and_apply_volume_factor_s32(reinterpret_cast<ma_int32 *>(v0.data),reinterpret_cast<const ma_int32 *>(v1.data),v2,v3);return {};
}
if(name=="ma_copy_and_apply_volume_factor_u8") {if(c.args.size()!=4)throw BindingError("Argument count mismatch");
auto v2=c.arg(2).number<ma_uint64>();
auto v3=c.arg(3).number<float>();
auto v0=pcm(c,c.arg(0),v2,ma_format_u8,1);
auto v1=pcm(c,c.arg(1),v2,ma_format_u8,1);
ma_copy_and_apply_volume_factor_u8(reinterpret_cast<ma_uint8 *>(v0.data),reinterpret_cast<const ma_uint8 *>(v1.data),v2,v3);return {};
}
if(name=="ma_deinterleave_pcm_frames") {if(c.args.size()!=5)throw BindingError("Argument count mismatch");
auto format=c.arg(0).number<ma_format>();auto channels=c.arg(1).number<ma_uint32>();auto count=c.arg(2).number<ma_uint64>();if(channels>MA_MAX_CHANNELS)throw BindingError("Too many channels");
auto input=pcm(c,c.arg(3),count,format,channels);const auto& array=c.arg(4).array();if(array.size()!=channels)throw BindingError("Channel buffer count mismatch");std::vector<void*> channelsOut;for(const auto& v:array)channelsOut.push_back(pcm(c,v,count,format,1).data);
ma_deinterleave_pcm_frames(format,channels,count,input.data,channelsOut.data());return {};
}
if(name=="ma_interleave_pcm_frames") {if(c.args.size()!=5)throw BindingError("Argument count mismatch");
auto format=c.arg(0).number<ma_format>();auto channels=c.arg(1).number<ma_uint32>();auto count=c.arg(2).number<ma_uint64>();if(channels>MA_MAX_CHANNELS)throw BindingError("Too many channels");
const auto& array=c.arg(3).array();if(array.size()!=channels)throw BindingError("Channel buffer count mismatch");std::vector<const void*> channelsIn;for(const auto& v:array)channelsIn.push_back(pcm(c,v,count,format,1).data);auto output=pcm(c,c.arg(4),count,format,channels);
ma_interleave_pcm_frames(format,channels,count,channelsIn.data(),output.data);return {};
}
if(name=="ma_mix_pcm_frames_f32") {if(c.args.size()!=5)throw BindingError("Argument count mismatch");
auto v2=c.arg(2).number<ma_uint64>();
auto v3=c.arg(3).number<ma_uint32>();
auto v4=c.arg(4).number<float>();
auto v0=pcm(c,c.arg(0),v2,ma_format_f32,v3);
auto v1=pcm(c,c.arg(1),v2,ma_format_f32,v3);
return ma_mix_pcm_frames_f32(reinterpret_cast<float *>(v0.data),reinterpret_cast<const float *>(v1.data),v2,v3,v4);
}
