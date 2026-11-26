# API coverage

Pinned upstream: miniaudio 0.11.26. Public declaration inventory: 931.

An adapted declaration means a callable adapter exists. Compilation, a test reference, a passing representative suite, and real-device evidence are separate claims. Native providers require compiled C++ implementations and are not synchronous GML callbacks. Allocator arguments omitted from facades select library defaults.

Host/Runner columns below identify static references in test sources; successful runs are recorded in `../handover/current/status.md`. No per-function pass is inferred for uncalled adapters.

| Adapter | Count |
|---|---:|
| generated | 656 |
| manual | 275 |

| Upstream | Adapter | Test source references |
|---|---|---|
| `ma_aligned_free` | manual | host source |
| `ma_aligned_malloc` | manual | host source |
| `ma_apply_volume_factor_f32` | manual |  |
| `ma_apply_volume_factor_pcm_frames` | manual |  |
| `ma_apply_volume_factor_pcm_frames_f32` | manual |  |
| `ma_apply_volume_factor_pcm_frames_s16` | manual |  |
| `ma_apply_volume_factor_pcm_frames_s24` | manual |  |
| `ma_apply_volume_factor_pcm_frames_s32` | manual |  |
| `ma_apply_volume_factor_pcm_frames_u8` | manual |  |
| `ma_apply_volume_factor_s16` | manual |  |
| `ma_apply_volume_factor_s24` | manual |  |
| `ma_apply_volume_factor_s32` | manual |  |
| `ma_apply_volume_factor_u8` | manual |  |
| `ma_async_notification_event_init` | generated |  |
| `ma_async_notification_event_signal` | generated |  |
| `ma_async_notification_event_uninit` | generated |  |
| `ma_async_notification_event_wait` | generated |  |
| `ma_async_notification_poll_init` | manual |  |
| `ma_async_notification_poll_is_signalled` | generated |  |
| `ma_async_notification_signal` | manual |  |
| `ma_audio_buffer_alloc_and_init` | manual |  |
| `ma_audio_buffer_at_end` | generated |  |
| `ma_audio_buffer_config_init` | manual | host source |
| `ma_audio_buffer_get_available_frames` | generated |  |
| `ma_audio_buffer_get_cursor_in_pcm_frames` | generated |  |
| `ma_audio_buffer_get_length_in_pcm_frames` | generated |  |
| `ma_audio_buffer_init` | generated |  |
| `ma_audio_buffer_init_copy` | generated |  |
| `ma_audio_buffer_map` | manual |  |
| `ma_audio_buffer_read_pcm_frames` | manual |  |
| `ma_audio_buffer_ref_at_end` | generated |  |
| `ma_audio_buffer_ref_get_available_frames` | generated |  |
| `ma_audio_buffer_ref_get_cursor_in_pcm_frames` | generated |  |
| `ma_audio_buffer_ref_get_length_in_pcm_frames` | generated |  |
| `ma_audio_buffer_ref_init` | manual | host source |
| `ma_audio_buffer_ref_map` | manual | host source |
| `ma_audio_buffer_ref_read_pcm_frames` | manual |  |
| `ma_audio_buffer_ref_seek_to_pcm_frame` | generated | host source |
| `ma_audio_buffer_ref_set_data` | manual | host source |
| `ma_audio_buffer_ref_uninit` | generated | host source |
| `ma_audio_buffer_ref_unmap` | manual | host source |
| `ma_audio_buffer_seek_to_pcm_frame` | generated |  |
| `ma_audio_buffer_uninit` | generated |  |
| `ma_audio_buffer_uninit_and_free` | manual |  |
| `ma_audio_buffer_unmap` | manual |  |
| `ma_biquad_clear_cache` | generated |  |
| `ma_biquad_config_init` | generated |  |
| `ma_biquad_get_heap_size` | generated |  |
| `ma_biquad_get_latency` | generated |  |
| `ma_biquad_init` | generated |  |
| `ma_biquad_init_preallocated` | manual |  |
| `ma_biquad_node_config_init` | generated |  |
| `ma_biquad_node_init` | generated |  |
| `ma_biquad_node_reinit` | generated |  |
| `ma_biquad_node_uninit` | generated |  |
| `ma_biquad_process_pcm_frames` | manual |  |
| `ma_biquad_reinit` | generated |  |
| `ma_biquad_uninit` | generated |  |
| `ma_blend_f32` | manual |  |
| `ma_bpf2_config_init` | generated |  |
| `ma_bpf2_get_heap_size` | generated |  |
| `ma_bpf2_get_latency` | generated |  |
| `ma_bpf2_init` | generated |  |
| `ma_bpf2_init_preallocated` | manual |  |
| `ma_bpf2_process_pcm_frames` | manual |  |
| `ma_bpf2_reinit` | generated |  |
| `ma_bpf2_uninit` | generated |  |
| `ma_bpf_config_init` | generated |  |
| `ma_bpf_get_heap_size` | generated |  |
| `ma_bpf_get_latency` | generated |  |
| `ma_bpf_init` | generated |  |
| `ma_bpf_init_preallocated` | manual |  |
| `ma_bpf_node_config_init` | generated |  |
| `ma_bpf_node_init` | generated |  |
| `ma_bpf_node_reinit` | generated |  |
| `ma_bpf_node_uninit` | generated |  |
| `ma_bpf_process_pcm_frames` | manual |  |
| `ma_bpf_reinit` | generated |  |
| `ma_bpf_uninit` | generated |  |
| `ma_calculate_buffer_size_in_frames_from_descriptor` | generated |  |
| `ma_calculate_buffer_size_in_frames_from_milliseconds` | generated |  |
| `ma_calculate_buffer_size_in_milliseconds_from_frames` | generated |  |
| `ma_calloc` | manual |  |
| `ma_channel_converter_config_init` | manual | host source |
| `ma_channel_converter_get_heap_size` | generated |  |
| `ma_channel_converter_get_input_channel_map` | manual |  |
| `ma_channel_converter_get_output_channel_map` | manual |  |
| `ma_channel_converter_init` | generated | host source |
| `ma_channel_converter_init_preallocated` | manual |  |
| `ma_channel_converter_process_pcm_frames` | manual |  |
| `ma_channel_converter_uninit` | generated |  |
| `ma_channel_map_contains_channel_position` | manual |  |
| `ma_channel_map_copy` | manual |  |
| `ma_channel_map_copy_or_default` | manual |  |
| `ma_channel_map_find_channel_position` | manual |  |
| `ma_channel_map_get_channel` | manual |  |
| `ma_channel_map_init_blank` | manual |  |
| `ma_channel_map_init_standard` | manual |  |
| `ma_channel_map_is_blank` | manual |  |
| `ma_channel_map_is_equal` | manual |  |
| `ma_channel_map_is_valid` | manual |  |
| `ma_channel_map_to_string` | manual |  |
| `ma_channel_position_to_string` | generated |  |
| `ma_clip_pcm_frames` | manual |  |
| `ma_clip_samples_f32` | manual |  |
| `ma_clip_samples_s16` | manual |  |
| `ma_clip_samples_s24` | manual |  |
| `ma_clip_samples_s32` | manual |  |
| `ma_clip_samples_u8` | manual |  |
| `ma_context_config_init` | generated |  |
| `ma_context_enumerate_devices` | generated |  |
| `ma_context_get_device_info` | generated |  |
| `ma_context_get_devices` | manual | Runner source |
| `ma_context_get_log` | generated |  |
| `ma_context_init` | manual | host source, Runner source |
| `ma_context_is_loopback_supported` | generated |  |
| `ma_context_sizeof` | generated |  |
| `ma_context_uninit` | generated | host source, Runner source |
| `ma_convert_frames` | manual |  |
| `ma_convert_frames_ex` | manual |  |
| `ma_convert_pcm_frames_format` | manual |  |
| `ma_copy_and_apply_volume_and_clip_pcm_frames` | manual |  |
| `ma_copy_and_apply_volume_and_clip_samples_f32` | manual |  |
| `ma_copy_and_apply_volume_and_clip_samples_s16` | manual |  |
| `ma_copy_and_apply_volume_and_clip_samples_s24` | manual |  |
| `ma_copy_and_apply_volume_and_clip_samples_s32` | manual |  |
| `ma_copy_and_apply_volume_and_clip_samples_u8` | manual |  |
| `ma_copy_and_apply_volume_factor_f32` | manual |  |
| `ma_copy_and_apply_volume_factor_pcm_frames` | manual |  |
| `ma_copy_and_apply_volume_factor_pcm_frames_f32` | manual |  |
| `ma_copy_and_apply_volume_factor_pcm_frames_s16` | manual |  |
| `ma_copy_and_apply_volume_factor_pcm_frames_s24` | manual |  |
| `ma_copy_and_apply_volume_factor_pcm_frames_s32` | manual |  |
| `ma_copy_and_apply_volume_factor_pcm_frames_u8` | manual |  |
| `ma_copy_and_apply_volume_factor_per_channel_f32` | manual |  |
| `ma_copy_and_apply_volume_factor_s16` | manual |  |
| `ma_copy_and_apply_volume_factor_s24` | manual |  |
| `ma_copy_and_apply_volume_factor_s32` | manual |  |
| `ma_copy_and_apply_volume_factor_u8` | manual |  |
| `ma_copy_pcm_frames` | manual | Runner source |
| `ma_data_converter_config_init` | generated |  |
| `ma_data_converter_config_init_default` | generated |  |
| `ma_data_converter_get_expected_output_frame_count` | generated |  |
| `ma_data_converter_get_heap_size` | generated |  |
| `ma_data_converter_get_input_channel_map` | manual |  |
| `ma_data_converter_get_input_latency` | generated |  |
| `ma_data_converter_get_output_channel_map` | manual |  |
| `ma_data_converter_get_output_latency` | generated |  |
| `ma_data_converter_get_required_input_frame_count` | generated |  |
| `ma_data_converter_init` | generated |  |
| `ma_data_converter_init_preallocated` | manual |  |
| `ma_data_converter_process_pcm_frames` | manual |  |
| `ma_data_converter_reset` | generated |  |
| `ma_data_converter_set_rate` | generated |  |
| `ma_data_converter_set_rate_ratio` | generated |  |
| `ma_data_converter_uninit` | generated |  |
| `ma_data_source_config_init` | generated |  |
| `ma_data_source_get_current` | generated |  |
| `ma_data_source_get_cursor_in_pcm_frames` | generated |  |
| `ma_data_source_get_cursor_in_seconds` | generated |  |
| `ma_data_source_get_data_format` | manual | host source |
| `ma_data_source_get_length_in_pcm_frames` | generated |  |
| `ma_data_source_get_length_in_seconds` | generated |  |
| `ma_data_source_get_loop_point_in_pcm_frames` | generated |  |
| `ma_data_source_get_next` | generated | host source |
| `ma_data_source_get_next_callback` | manual |  |
| `ma_data_source_get_range_in_pcm_frames` | generated |  |
| `ma_data_source_init` | manual |  |
| `ma_data_source_is_looping` | generated |  |
| `ma_data_source_node_config_init` | manual |  |
| `ma_data_source_node_init` | generated |  |
| `ma_data_source_node_is_looping` | generated |  |
| `ma_data_source_node_set_looping` | generated |  |
| `ma_data_source_node_uninit` | generated |  |
| `ma_data_source_read_pcm_frames` | manual | host source |
| `ma_data_source_seek_pcm_frames` | generated |  |
| `ma_data_source_seek_seconds` | generated |  |
| `ma_data_source_seek_to_pcm_frame` | generated | host source |
| `ma_data_source_seek_to_second` | generated |  |
| `ma_data_source_set_current` | manual |  |
| `ma_data_source_set_loop_point_in_pcm_frames` | generated |  |
| `ma_data_source_set_looping` | generated |  |
| `ma_data_source_set_next` | manual | host source |
| `ma_data_source_set_next_callback` | generated |  |
| `ma_data_source_set_range_in_pcm_frames` | generated |  |
| `ma_data_source_uninit` | manual |  |
| `ma_decode_file` | manual |  |
| `ma_decode_from_vfs` | manual |  |
| `ma_decode_memory` | manual |  |
| `ma_decoder_config_init` | generated | host source |
| `ma_decoder_config_init_default` | generated |  |
| `ma_decoder_get_available_frames` | generated |  |
| `ma_decoder_get_cursor_in_pcm_frames` | generated |  |
| `ma_decoder_get_data_format` | manual | host source |
| `ma_decoder_get_length_in_pcm_frames` | generated |  |
| `ma_decoder_init` | generated |  |
| `ma_decoder_init_file` | generated | host source |
| `ma_decoder_init_file_w` | generated |  |
| `ma_decoder_init_memory` | manual | host source |
| `ma_decoder_init_vfs` | generated |  |
| `ma_decoder_init_vfs_w` | generated |  |
| `ma_decoder_read_pcm_frames` | manual | host source |
| `ma_decoder_seek_to_pcm_frame` | generated | host source |
| `ma_decoder_uninit` | generated | host source |
| `ma_decoding_backend_config_init` | generated |  |
| `ma_default_vfs_init` | manual | host source |
| `ma_deinterleave_pcm_frames` | manual |  |
| `ma_delay_config_init` | generated |  |
| `ma_delay_get_decay` | generated |  |
| `ma_delay_get_dry` | generated |  |
| `ma_delay_get_wet` | generated |  |
| `ma_delay_init` | generated |  |
| `ma_delay_node_config_init` | generated |  |
| `ma_delay_node_get_decay` | generated |  |
| `ma_delay_node_get_dry` | generated |  |
| `ma_delay_node_get_wet` | generated |  |
| `ma_delay_node_init` | generated |  |
| `ma_delay_node_set_decay` | generated |  |
| `ma_delay_node_set_dry` | generated |  |
| `ma_delay_node_set_wet` | generated |  |
| `ma_delay_node_uninit` | generated |  |
| `ma_delay_process_pcm_frames` | manual |  |
| `ma_delay_set_decay` | generated |  |
| `ma_delay_set_dry` | generated |  |
| `ma_delay_set_wet` | generated |  |
| `ma_delay_uninit` | generated |  |
| `ma_device_config_init` | generated | host source |
| `ma_device_get_context` | generated |  |
| `ma_device_get_info` | manual |  |
| `ma_device_get_log` | generated |  |
| `ma_device_get_master_volume` | generated | host source |
| `ma_device_get_master_volume_db` | generated |  |
| `ma_device_get_name` | manual |  |
| `ma_device_get_state` | generated |  |
| `ma_device_handle_backend_data_callback` | manual |  |
| `ma_device_id_equal` | generated |  |
| `ma_device_init` | manual | host source |
| `ma_device_init_ex` | manual |  |
| `ma_device_is_started` | generated | host source |
| `ma_device_job_thread_config_init` | generated |  |
| `ma_device_job_thread_init` | generated |  |
| `ma_device_job_thread_next` | generated |  |
| `ma_device_job_thread_post` | generated |  |
| `ma_device_job_thread_uninit` | generated |  |
| `ma_device_post_init` | generated |  |
| `ma_device_set_master_volume` | manual | host source |
| `ma_device_set_master_volume_db` | manual |  |
| `ma_device_start` | manual | host source |
| `ma_device_stop` | manual | host source |
| `ma_device_uninit` | generated | host source |
| `ma_duplex_rb_init` | generated |  |
| `ma_duplex_rb_uninit` | generated |  |
| `ma_encoder_config_init` | generated | host source |
| `ma_encoder_init` | generated |  |
| `ma_encoder_init_file` | generated | host source |
| `ma_encoder_init_file_w` | generated |  |
| `ma_encoder_init_vfs` | generated |  |
| `ma_encoder_init_vfs_w` | generated |  |
| `ma_encoder_uninit` | generated | host source |
| `ma_encoder_write_pcm_frames` | manual | host source |
| `ma_engine_config_init` | generated | host source |
| `ma_engine_find_closest_listener` | generated |  |
| `ma_engine_get_channels` | generated |  |
| `ma_engine_get_device` | generated |  |
| `ma_engine_get_endpoint` | generated |  |
| `ma_engine_get_gain_db` | generated |  |
| `ma_engine_get_listener_count` | generated |  |
| `ma_engine_get_log` | generated |  |
| `ma_engine_get_node_graph` | generated | host source |
| `ma_engine_get_resource_manager` | generated |  |
| `ma_engine_get_sample_rate` | generated |  |
| `ma_engine_get_time` | generated |  |
| `ma_engine_get_time_in_milliseconds` | generated |  |
| `ma_engine_get_time_in_pcm_frames` | generated |  |
| `ma_engine_get_volume` | generated |  |
| `ma_engine_init` | generated | host source |
| `ma_engine_listener_get_cone` | generated |  |
| `ma_engine_listener_get_direction` | generated |  |
| `ma_engine_listener_get_position` | generated |  |
| `ma_engine_listener_get_velocity` | generated |  |
| `ma_engine_listener_get_world_up` | generated |  |
| `ma_engine_listener_is_enabled` | generated |  |
| `ma_engine_listener_set_cone` | generated |  |
| `ma_engine_listener_set_direction` | generated |  |
| `ma_engine_listener_set_enabled` | generated |  |
| `ma_engine_listener_set_position` | generated |  |
| `ma_engine_listener_set_velocity` | generated |  |
| `ma_engine_listener_set_world_up` | generated |  |
| `ma_engine_node_config_init` | generated | host source |
| `ma_engine_node_get_heap_size` | generated | host source |
| `ma_engine_node_init` | generated |  |
| `ma_engine_node_init_preallocated` | manual | host source |
| `ma_engine_node_uninit` | generated | host source |
| `ma_engine_play_sound` | generated |  |
| `ma_engine_play_sound_ex` | generated |  |
| `ma_engine_read_pcm_frames` | manual | host source |
| `ma_engine_set_gain_db` | generated |  |
| `ma_engine_set_time` | generated |  |
| `ma_engine_set_time_in_milliseconds` | generated |  |
| `ma_engine_set_time_in_pcm_frames` | generated |  |
| `ma_engine_set_volume` | generated |  |
| `ma_engine_start` | manual |  |
| `ma_engine_stop` | manual |  |
| `ma_engine_uninit` | generated | host source |
| `ma_event_init` | manual |  |
| `ma_event_signal` | manual |  |
| `ma_event_uninit` | manual |  |
| `ma_event_wait` | manual |  |
| `ma_fader_config_init` | generated |  |
| `ma_fader_get_current_volume` | generated |  |
| `ma_fader_get_data_format` | generated |  |
| `ma_fader_init` | generated |  |
| `ma_fader_process_pcm_frames` | manual |  |
| `ma_fader_set_fade` | generated |  |
| `ma_fader_set_fade_ex` | generated |  |
| `ma_fence_acquire` | generated |  |
| `ma_fence_init` | generated |  |
| `ma_fence_release` | generated |  |
| `ma_fence_uninit` | generated |  |
| `ma_fence_wait` | generated |  |
| `ma_free` | manual | host source |
| `ma_gainer_config_init` | generated |  |
| `ma_gainer_get_heap_size` | generated |  |
| `ma_gainer_get_master_volume` | generated |  |
| `ma_gainer_init` | generated |  |
| `ma_gainer_init_preallocated` | manual |  |
| `ma_gainer_process_pcm_frames` | manual |  |
| `ma_gainer_set_gain` | generated |  |
| `ma_gainer_set_gains` | manual |  |
| `ma_gainer_set_master_volume` | generated |  |
| `ma_gainer_uninit` | generated |  |
| `ma_get_backend_from_name` | generated |  |
| `ma_get_backend_name` | generated |  |
| `ma_get_bytes_per_sample` | generated |  |
| `ma_get_enabled_backends` | manual |  |
| `ma_get_format_name` | generated |  |
| `ma_hishelf2_config_init` | generated |  |
| `ma_hishelf2_get_heap_size` | generated |  |
| `ma_hishelf2_get_latency` | generated |  |
| `ma_hishelf2_init` | generated |  |
| `ma_hishelf2_init_preallocated` | manual |  |
| `ma_hishelf2_process_pcm_frames` | manual |  |
| `ma_hishelf2_reinit` | generated |  |
| `ma_hishelf2_uninit` | generated |  |
| `ma_hishelf_node_config_init` | generated |  |
| `ma_hishelf_node_init` | generated |  |
| `ma_hishelf_node_reinit` | generated |  |
| `ma_hishelf_node_uninit` | generated |  |
| `ma_hpf1_config_init` | generated |  |
| `ma_hpf1_get_heap_size` | generated |  |
| `ma_hpf1_get_latency` | generated |  |
| `ma_hpf1_init` | generated |  |
| `ma_hpf1_init_preallocated` | manual |  |
| `ma_hpf1_process_pcm_frames` | manual |  |
| `ma_hpf1_reinit` | generated |  |
| `ma_hpf1_uninit` | generated |  |
| `ma_hpf2_config_init` | generated |  |
| `ma_hpf2_get_heap_size` | generated |  |
| `ma_hpf2_get_latency` | generated |  |
| `ma_hpf2_init` | generated |  |
| `ma_hpf2_init_preallocated` | manual |  |
| `ma_hpf2_process_pcm_frames` | manual |  |
| `ma_hpf2_reinit` | generated |  |
| `ma_hpf2_uninit` | generated |  |
| `ma_hpf_config_init` | generated |  |
| `ma_hpf_get_heap_size` | generated |  |
| `ma_hpf_get_latency` | generated |  |
| `ma_hpf_init` | generated |  |
| `ma_hpf_init_preallocated` | manual |  |
| `ma_hpf_node_config_init` | generated |  |
| `ma_hpf_node_init` | generated |  |
| `ma_hpf_node_reinit` | generated |  |
| `ma_hpf_node_uninit` | generated |  |
| `ma_hpf_process_pcm_frames` | manual |  |
| `ma_hpf_reinit` | generated |  |
| `ma_hpf_uninit` | generated |  |
| `ma_interleave_pcm_frames` | manual |  |
| `ma_is_backend_enabled` | generated |  |
| `ma_is_loopback_supported` | generated |  |
| `ma_job_init` | manual |  |
| `ma_job_process` | generated |  |
| `ma_job_queue_config_init` | generated |  |
| `ma_job_queue_get_heap_size` | generated |  |
| `ma_job_queue_init` | generated |  |
| `ma_job_queue_init_preallocated` | manual |  |
| `ma_job_queue_next` | manual |  |
| `ma_job_queue_post` | generated |  |
| `ma_job_queue_uninit` | generated |  |
| `ma_linear_resampler_config_init` | generated |  |
| `ma_linear_resampler_get_expected_output_frame_count` | generated |  |
| `ma_linear_resampler_get_heap_size` | generated |  |
| `ma_linear_resampler_get_input_latency` | generated |  |
| `ma_linear_resampler_get_output_latency` | generated |  |
| `ma_linear_resampler_get_required_input_frame_count` | generated |  |
| `ma_linear_resampler_init` | generated |  |
| `ma_linear_resampler_init_preallocated` | manual |  |
| `ma_linear_resampler_process_pcm_frames` | manual |  |
| `ma_linear_resampler_reset` | generated |  |
| `ma_linear_resampler_set_rate` | generated |  |
| `ma_linear_resampler_set_rate_ratio` | generated |  |
| `ma_linear_resampler_uninit` | generated |  |
| `ma_log_callback_init` | manual | host source |
| `ma_log_init` | generated | host source |
| `ma_log_level_to_string` | generated |  |
| `ma_log_post` | generated |  |
| `ma_log_postf` | manual | host source |
| `ma_log_postv` | manual | host source |
| `ma_log_register_callback` | generated | host source |
| `ma_log_uninit` | generated | host source |
| `ma_log_unregister_callback` | generated |  |
| `ma_loshelf2_config_init` | generated |  |
| `ma_loshelf2_get_heap_size` | generated |  |
| `ma_loshelf2_get_latency` | generated |  |
| `ma_loshelf2_init` | generated |  |
| `ma_loshelf2_init_preallocated` | manual |  |
| `ma_loshelf2_process_pcm_frames` | manual |  |
| `ma_loshelf2_reinit` | generated |  |
| `ma_loshelf2_uninit` | generated |  |
| `ma_loshelf_node_config_init` | generated |  |
| `ma_loshelf_node_init` | generated |  |
| `ma_loshelf_node_reinit` | generated |  |
| `ma_loshelf_node_uninit` | generated |  |
| `ma_lpf1_clear_cache` | generated |  |
| `ma_lpf1_config_init` | generated |  |
| `ma_lpf1_get_heap_size` | generated |  |
| `ma_lpf1_get_latency` | generated |  |
| `ma_lpf1_init` | generated |  |
| `ma_lpf1_init_preallocated` | manual |  |
| `ma_lpf1_process_pcm_frames` | manual |  |
| `ma_lpf1_reinit` | generated |  |
| `ma_lpf1_uninit` | generated |  |
| `ma_lpf2_clear_cache` | generated |  |
| `ma_lpf2_config_init` | generated | host source |
| `ma_lpf2_get_heap_size` | generated |  |
| `ma_lpf2_get_latency` | generated |  |
| `ma_lpf2_init` | generated | host source |
| `ma_lpf2_init_preallocated` | manual |  |
| `ma_lpf2_process_pcm_frames` | manual | host source |
| `ma_lpf2_reinit` | generated |  |
| `ma_lpf2_uninit` | generated | host source |
| `ma_lpf_clear_cache` | generated |  |
| `ma_lpf_config_init` | generated |  |
| `ma_lpf_get_heap_size` | generated |  |
| `ma_lpf_get_latency` | generated |  |
| `ma_lpf_init` | generated |  |
| `ma_lpf_init_preallocated` | manual |  |
| `ma_lpf_node_config_init` | generated |  |
| `ma_lpf_node_init` | generated |  |
| `ma_lpf_node_reinit` | generated |  |
| `ma_lpf_node_uninit` | generated |  |
| `ma_lpf_process_pcm_frames` | manual |  |
| `ma_lpf_reinit` | generated |  |
| `ma_lpf_uninit` | generated |  |
| `ma_malloc` | manual |  |
| `ma_mix_pcm_frames_f32` | manual |  |
| `ma_mutex_init` | manual |  |
| `ma_mutex_lock` | manual |  |
| `ma_mutex_uninit` | manual |  |
| `ma_mutex_unlock` | manual |  |
| `ma_node_attach_output_bus` | manual |  |
| `ma_node_config_init` | generated |  |
| `ma_node_detach_all_output_buses` | manual |  |
| `ma_node_detach_output_bus` | manual |  |
| `ma_node_get_heap_size` | generated |  |
| `ma_node_get_input_bus_count` | generated |  |
| `ma_node_get_input_channels` | generated |  |
| `ma_node_get_node_graph` | generated |  |
| `ma_node_get_output_bus_count` | generated | host source |
| `ma_node_get_output_bus_volume` | generated |  |
| `ma_node_get_output_channels` | generated |  |
| `ma_node_get_state` | generated |  |
| `ma_node_get_state_by_time` | generated |  |
| `ma_node_get_state_by_time_range` | generated |  |
| `ma_node_get_state_time` | generated |  |
| `ma_node_get_time` | generated | Runner source |
| `ma_node_graph_config_init` | generated | Runner source |
| `ma_node_graph_get_channels` | generated |  |
| `ma_node_graph_get_endpoint` | generated | Runner source |
| `ma_node_graph_get_processing_size_in_frames` | generated |  |
| `ma_node_graph_get_time` | generated |  |
| `ma_node_graph_init` | generated | Runner source |
| `ma_node_graph_read_pcm_frames` | manual |  |
| `ma_node_graph_set_time` | generated |  |
| `ma_node_graph_uninit` | generated | Runner source |
| `ma_node_init` | manual |  |
| `ma_node_init_preallocated` | manual |  |
| `ma_node_set_output_bus_volume` | generated |  |
| `ma_node_set_state` | generated |  |
| `ma_node_set_state_time` | generated |  |
| `ma_node_set_time` | generated | Runner source |
| `ma_node_uninit` | manual |  |
| `ma_noise_config_init` | generated |  |
| `ma_noise_get_heap_size` | generated |  |
| `ma_noise_init` | generated |  |
| `ma_noise_init_preallocated` | manual |  |
| `ma_noise_read_pcm_frames` | manual |  |
| `ma_noise_set_amplitude` | generated |  |
| `ma_noise_set_seed` | generated |  |
| `ma_noise_set_type` | generated |  |
| `ma_noise_uninit` | generated |  |
| `ma_notch2_config_init` | generated |  |
| `ma_notch2_get_heap_size` | generated |  |
| `ma_notch2_get_latency` | generated |  |
| `ma_notch2_init` | generated |  |
| `ma_notch2_init_preallocated` | manual |  |
| `ma_notch2_process_pcm_frames` | manual |  |
| `ma_notch2_reinit` | generated |  |
| `ma_notch2_uninit` | generated |  |
| `ma_notch_node_config_init` | generated |  |
| `ma_notch_node_init` | generated |  |
| `ma_notch_node_reinit` | generated |  |
| `ma_notch_node_uninit` | generated |  |
| `ma_offset_pcm_frames_const_ptr` | manual | host source |
| `ma_offset_pcm_frames_ptr` | manual |  |
| `ma_paged_audio_buffer_config_init` | generated |  |
| `ma_paged_audio_buffer_data_allocate_and_append_page` | manual |  |
| `ma_paged_audio_buffer_data_allocate_page` | manual | host source |
| `ma_paged_audio_buffer_data_append_page` | manual | host source |
| `ma_paged_audio_buffer_data_free_page` | manual | host source |
| `ma_paged_audio_buffer_data_get_head` | generated |  |
| `ma_paged_audio_buffer_data_get_length_in_pcm_frames` | generated |  |
| `ma_paged_audio_buffer_data_get_tail` | generated |  |
| `ma_paged_audio_buffer_data_init` | generated | host source |
| `ma_paged_audio_buffer_data_uninit` | generated | host source |
| `ma_paged_audio_buffer_get_cursor_in_pcm_frames` | generated |  |
| `ma_paged_audio_buffer_get_length_in_pcm_frames` | generated |  |
| `ma_paged_audio_buffer_init` | generated |  |
| `ma_paged_audio_buffer_read_pcm_frames` | manual |  |
| `ma_paged_audio_buffer_seek_to_pcm_frame` | generated |  |
| `ma_paged_audio_buffer_uninit` | generated |  |
| `ma_panner_config_init` | generated |  |
| `ma_panner_get_mode` | generated |  |
| `ma_panner_get_pan` | generated |  |
| `ma_panner_init` | generated |  |
| `ma_panner_process_pcm_frames` | manual |  |
| `ma_panner_set_mode` | generated |  |
| `ma_panner_set_pan` | generated |  |
| `ma_pcm_convert` | manual |  |
| `ma_pcm_f32_to_s16` | manual | Runner source |
| `ma_pcm_f32_to_s24` | manual |  |
| `ma_pcm_f32_to_s32` | manual |  |
| `ma_pcm_f32_to_u8` | manual |  |
| `ma_pcm_rb_acquire_read` | manual |  |
| `ma_pcm_rb_acquire_write` | manual |  |
| `ma_pcm_rb_available_read` | manual |  |
| `ma_pcm_rb_available_write` | manual |  |
| `ma_pcm_rb_commit_read` | manual |  |
| `ma_pcm_rb_commit_write` | manual |  |
| `ma_pcm_rb_get_channels` | manual |  |
| `ma_pcm_rb_get_format` | manual |  |
| `ma_pcm_rb_get_sample_rate` | manual |  |
| `ma_pcm_rb_get_subbuffer_offset` | manual |  |
| `ma_pcm_rb_get_subbuffer_ptr` | manual |  |
| `ma_pcm_rb_get_subbuffer_size` | manual |  |
| `ma_pcm_rb_get_subbuffer_stride` | manual |  |
| `ma_pcm_rb_init` | manual |  |
| `ma_pcm_rb_init_ex` | manual |  |
| `ma_pcm_rb_pointer_distance` | manual |  |
| `ma_pcm_rb_reset` | manual |  |
| `ma_pcm_rb_seek_read` | manual |  |
| `ma_pcm_rb_seek_write` | manual |  |
| `ma_pcm_rb_set_sample_rate` | manual |  |
| `ma_pcm_rb_uninit` | manual |  |
| `ma_pcm_s16_to_f32` | manual |  |
| `ma_pcm_s16_to_s24` | manual |  |
| `ma_pcm_s16_to_s32` | manual |  |
| `ma_pcm_s16_to_u8` | manual |  |
| `ma_pcm_s24_to_f32` | manual |  |
| `ma_pcm_s24_to_s16` | manual |  |
| `ma_pcm_s24_to_s32` | manual |  |
| `ma_pcm_s24_to_u8` | manual |  |
| `ma_pcm_s32_to_f32` | manual |  |
| `ma_pcm_s32_to_s16` | manual |  |
| `ma_pcm_s32_to_s24` | manual |  |
| `ma_pcm_s32_to_u8` | manual |  |
| `ma_pcm_u8_to_f32` | manual |  |
| `ma_pcm_u8_to_s16` | manual |  |
| `ma_pcm_u8_to_s24` | manual |  |
| `ma_pcm_u8_to_s32` | manual |  |
| `ma_peak2_config_init` | generated |  |
| `ma_peak2_get_heap_size` | generated |  |
| `ma_peak2_get_latency` | generated |  |
| `ma_peak2_init` | generated |  |
| `ma_peak2_init_preallocated` | manual |  |
| `ma_peak2_process_pcm_frames` | manual |  |
| `ma_peak2_reinit` | generated |  |
| `ma_peak2_uninit` | generated |  |
| `ma_peak_node_config_init` | generated |  |
| `ma_peak_node_init` | generated |  |
| `ma_peak_node_reinit` | generated |  |
| `ma_peak_node_uninit` | generated |  |
| `ma_pulsewave_config_init` | generated |  |
| `ma_pulsewave_init` | generated |  |
| `ma_pulsewave_read_pcm_frames` | manual |  |
| `ma_pulsewave_seek_to_pcm_frame` | generated |  |
| `ma_pulsewave_set_amplitude` | generated |  |
| `ma_pulsewave_set_duty_cycle` | generated |  |
| `ma_pulsewave_set_frequency` | generated |  |
| `ma_pulsewave_set_sample_rate` | generated |  |
| `ma_pulsewave_uninit` | generated |  |
| `ma_rb_acquire_read` | manual | host source |
| `ma_rb_acquire_write` | manual | host source |
| `ma_rb_available_read` | manual |  |
| `ma_rb_available_write` | manual |  |
| `ma_rb_commit_read` | manual | host source |
| `ma_rb_commit_write` | manual | host source |
| `ma_rb_get_subbuffer_offset` | manual |  |
| `ma_rb_get_subbuffer_ptr` | manual |  |
| `ma_rb_get_subbuffer_size` | manual |  |
| `ma_rb_get_subbuffer_stride` | manual |  |
| `ma_rb_init` | manual | host source |
| `ma_rb_init_ex` | manual |  |
| `ma_rb_pointer_distance` | manual |  |
| `ma_rb_reset` | manual | host source |
| `ma_rb_seek_read` | manual |  |
| `ma_rb_seek_write` | manual |  |
| `ma_rb_uninit` | manual | host source |
| `ma_realloc` | manual |  |
| `ma_resampler_config_init` | generated |  |
| `ma_resampler_get_expected_output_frame_count` | generated |  |
| `ma_resampler_get_heap_size` | generated |  |
| `ma_resampler_get_input_latency` | generated |  |
| `ma_resampler_get_output_latency` | generated |  |
| `ma_resampler_get_required_input_frame_count` | generated |  |
| `ma_resampler_init` | generated | host source |
| `ma_resampler_init_preallocated` | manual |  |
| `ma_resampler_process_pcm_frames` | manual |  |
| `ma_resampler_reset` | generated |  |
| `ma_resampler_set_rate` | generated |  |
| `ma_resampler_set_rate_ratio` | generated |  |
| `ma_resampler_uninit` | generated | host source |
| `ma_resource_manager_config_init` | generated |  |
| `ma_resource_manager_data_buffer_get_available_frames` | generated |  |
| `ma_resource_manager_data_buffer_get_cursor_in_pcm_frames` | generated |  |
| `ma_resource_manager_data_buffer_get_data_format` | manual |  |
| `ma_resource_manager_data_buffer_get_length_in_pcm_frames` | generated |  |
| `ma_resource_manager_data_buffer_init` | generated |  |
| `ma_resource_manager_data_buffer_init_copy` | generated |  |
| `ma_resource_manager_data_buffer_init_ex` | generated |  |
| `ma_resource_manager_data_buffer_init_w` | generated |  |
| `ma_resource_manager_data_buffer_is_looping` | generated |  |
| `ma_resource_manager_data_buffer_read_pcm_frames` | manual |  |
| `ma_resource_manager_data_buffer_result` | generated |  |
| `ma_resource_manager_data_buffer_seek_to_pcm_frame` | generated |  |
| `ma_resource_manager_data_buffer_set_looping` | generated |  |
| `ma_resource_manager_data_buffer_uninit` | generated |  |
| `ma_resource_manager_data_source_config_init` | generated |  |
| `ma_resource_manager_data_source_get_available_frames` | generated |  |
| `ma_resource_manager_data_source_get_cursor_in_pcm_frames` | generated |  |
| `ma_resource_manager_data_source_get_data_format` | manual |  |
| `ma_resource_manager_data_source_get_length_in_pcm_frames` | generated |  |
| `ma_resource_manager_data_source_init` | generated |  |
| `ma_resource_manager_data_source_init_copy` | generated |  |
| `ma_resource_manager_data_source_init_ex` | generated |  |
| `ma_resource_manager_data_source_init_w` | generated |  |
| `ma_resource_manager_data_source_is_looping` | generated |  |
| `ma_resource_manager_data_source_read_pcm_frames` | manual |  |
| `ma_resource_manager_data_source_result` | generated |  |
| `ma_resource_manager_data_source_seek_to_pcm_frame` | generated |  |
| `ma_resource_manager_data_source_set_looping` | generated |  |
| `ma_resource_manager_data_source_uninit` | generated |  |
| `ma_resource_manager_data_stream_get_available_frames` | generated |  |
| `ma_resource_manager_data_stream_get_cursor_in_pcm_frames` | generated |  |
| `ma_resource_manager_data_stream_get_data_format` | manual |  |
| `ma_resource_manager_data_stream_get_length_in_pcm_frames` | generated |  |
| `ma_resource_manager_data_stream_init` | generated |  |
| `ma_resource_manager_data_stream_init_ex` | generated |  |
| `ma_resource_manager_data_stream_init_w` | generated |  |
| `ma_resource_manager_data_stream_is_looping` | generated |  |
| `ma_resource_manager_data_stream_read_pcm_frames` | manual |  |
| `ma_resource_manager_data_stream_result` | generated |  |
| `ma_resource_manager_data_stream_seek_to_pcm_frame` | generated |  |
| `ma_resource_manager_data_stream_set_looping` | generated |  |
| `ma_resource_manager_data_stream_uninit` | generated |  |
| `ma_resource_manager_get_log` | generated |  |
| `ma_resource_manager_init` | generated |  |
| `ma_resource_manager_next_job` | generated |  |
| `ma_resource_manager_pipeline_notifications_init` | generated |  |
| `ma_resource_manager_post_job` | generated |  |
| `ma_resource_manager_post_job_quit` | generated |  |
| `ma_resource_manager_process_job` | generated |  |
| `ma_resource_manager_process_next_job` | generated |  |
| `ma_resource_manager_register_decoded_data` | manual |  |
| `ma_resource_manager_register_decoded_data_w` | manual |  |
| `ma_resource_manager_register_encoded_data` | manual |  |
| `ma_resource_manager_register_encoded_data_w` | manual |  |
| `ma_resource_manager_register_file` | generated |  |
| `ma_resource_manager_register_file_w` | generated |  |
| `ma_resource_manager_uninit` | generated |  |
| `ma_resource_manager_unregister_data` | generated |  |
| `ma_resource_manager_unregister_data_w` | generated |  |
| `ma_resource_manager_unregister_file` | generated |  |
| `ma_resource_manager_unregister_file_w` | generated |  |
| `ma_result_description` | generated |  |
| `ma_semaphore_init` | manual |  |
| `ma_semaphore_release` | manual |  |
| `ma_semaphore_uninit` | manual |  |
| `ma_semaphore_wait` | manual |  |
| `ma_silence_pcm_frames` | manual |  |
| `ma_slot_allocator_alloc` | generated |  |
| `ma_slot_allocator_config_init` | generated |  |
| `ma_slot_allocator_free` | generated |  |
| `ma_slot_allocator_get_heap_size` | generated |  |
| `ma_slot_allocator_init` | generated |  |
| `ma_slot_allocator_init_preallocated` | manual |  |
| `ma_slot_allocator_uninit` | generated |  |
| `ma_sound_at_end` | generated |  |
| `ma_sound_config_init` | generated |  |
| `ma_sound_config_init_2` | generated | host source |
| `ma_sound_get_attenuation_model` | generated |  |
| `ma_sound_get_cone` | generated |  |
| `ma_sound_get_current_fade_volume` | generated |  |
| `ma_sound_get_cursor_in_pcm_frames` | generated |  |
| `ma_sound_get_cursor_in_seconds` | generated |  |
| `ma_sound_get_data_format` | manual |  |
| `ma_sound_get_data_source` | generated |  |
| `ma_sound_get_direction` | generated |  |
| `ma_sound_get_direction_to_listener` | generated |  |
| `ma_sound_get_directional_attenuation_factor` | generated |  |
| `ma_sound_get_doppler_factor` | generated |  |
| `ma_sound_get_engine` | generated |  |
| `ma_sound_get_length_in_pcm_frames` | generated |  |
| `ma_sound_get_length_in_seconds` | generated |  |
| `ma_sound_get_listener_index` | generated |  |
| `ma_sound_get_max_distance` | generated |  |
| `ma_sound_get_max_gain` | generated |  |
| `ma_sound_get_min_distance` | generated |  |
| `ma_sound_get_min_gain` | generated |  |
| `ma_sound_get_pan` | generated |  |
| `ma_sound_get_pan_mode` | generated |  |
| `ma_sound_get_pinned_listener_index` | generated |  |
| `ma_sound_get_pitch` | generated |  |
| `ma_sound_get_position` | generated |  |
| `ma_sound_get_positioning` | generated |  |
| `ma_sound_get_rolloff` | generated |  |
| `ma_sound_get_time_in_milliseconds` | generated |  |
| `ma_sound_get_time_in_pcm_frames` | generated |  |
| `ma_sound_get_velocity` | generated |  |
| `ma_sound_get_volume` | generated |  |
| `ma_sound_group_config_init` | generated |  |
| `ma_sound_group_config_init_2` | generated |  |
| `ma_sound_group_get_attenuation_model` | generated |  |
| `ma_sound_group_get_cone` | generated |  |
| `ma_sound_group_get_current_fade_volume` | generated |  |
| `ma_sound_group_get_direction` | generated |  |
| `ma_sound_group_get_direction_to_listener` | generated |  |
| `ma_sound_group_get_directional_attenuation_factor` | generated |  |
| `ma_sound_group_get_doppler_factor` | generated |  |
| `ma_sound_group_get_engine` | generated |  |
| `ma_sound_group_get_listener_index` | generated |  |
| `ma_sound_group_get_max_distance` | generated |  |
| `ma_sound_group_get_max_gain` | generated |  |
| `ma_sound_group_get_min_distance` | generated |  |
| `ma_sound_group_get_min_gain` | generated |  |
| `ma_sound_group_get_pan` | generated |  |
| `ma_sound_group_get_pan_mode` | generated |  |
| `ma_sound_group_get_pinned_listener_index` | generated |  |
| `ma_sound_group_get_pitch` | generated |  |
| `ma_sound_group_get_position` | generated |  |
| `ma_sound_group_get_positioning` | generated |  |
| `ma_sound_group_get_rolloff` | generated |  |
| `ma_sound_group_get_time_in_pcm_frames` | generated |  |
| `ma_sound_group_get_velocity` | generated |  |
| `ma_sound_group_get_volume` | generated |  |
| `ma_sound_group_init` | generated |  |
| `ma_sound_group_init_ex` | generated |  |
| `ma_sound_group_is_playing` | generated |  |
| `ma_sound_group_is_spatialization_enabled` | generated |  |
| `ma_sound_group_set_attenuation_model` | generated |  |
| `ma_sound_group_set_cone` | generated |  |
| `ma_sound_group_set_direction` | generated |  |
| `ma_sound_group_set_directional_attenuation_factor` | generated |  |
| `ma_sound_group_set_doppler_factor` | generated |  |
| `ma_sound_group_set_fade_in_milliseconds` | generated |  |
| `ma_sound_group_set_fade_in_pcm_frames` | generated |  |
| `ma_sound_group_set_max_distance` | generated |  |
| `ma_sound_group_set_max_gain` | generated |  |
| `ma_sound_group_set_min_distance` | generated |  |
| `ma_sound_group_set_min_gain` | generated |  |
| `ma_sound_group_set_pan` | generated |  |
| `ma_sound_group_set_pan_mode` | generated |  |
| `ma_sound_group_set_pinned_listener_index` | generated |  |
| `ma_sound_group_set_pitch` | generated |  |
| `ma_sound_group_set_position` | generated |  |
| `ma_sound_group_set_positioning` | generated |  |
| `ma_sound_group_set_rolloff` | generated |  |
| `ma_sound_group_set_spatialization_enabled` | generated |  |
| `ma_sound_group_set_start_time_in_milliseconds` | generated |  |
| `ma_sound_group_set_start_time_in_pcm_frames` | generated |  |
| `ma_sound_group_set_stop_time_in_milliseconds` | generated |  |
| `ma_sound_group_set_stop_time_in_pcm_frames` | generated |  |
| `ma_sound_group_set_velocity` | generated |  |
| `ma_sound_group_set_volume` | generated |  |
| `ma_sound_group_start` | generated |  |
| `ma_sound_group_stop` | generated |  |
| `ma_sound_group_uninit` | generated |  |
| `ma_sound_init_copy` | generated |  |
| `ma_sound_init_ex` | generated |  |
| `ma_sound_init_from_data_source` | generated | host source |
| `ma_sound_init_from_file` | generated |  |
| `ma_sound_init_from_file_w` | generated |  |
| `ma_sound_is_looping` | generated |  |
| `ma_sound_is_playing` | generated |  |
| `ma_sound_is_spatialization_enabled` | generated |  |
| `ma_sound_reset_fade` | generated |  |
| `ma_sound_reset_start_time` | generated |  |
| `ma_sound_reset_stop_time` | generated |  |
| `ma_sound_reset_stop_time_and_fade` | generated |  |
| `ma_sound_seek_to_pcm_frame` | generated |  |
| `ma_sound_seek_to_second` | generated |  |
| `ma_sound_set_attenuation_model` | generated |  |
| `ma_sound_set_cone` | generated |  |
| `ma_sound_set_direction` | generated |  |
| `ma_sound_set_directional_attenuation_factor` | generated |  |
| `ma_sound_set_doppler_factor` | generated |  |
| `ma_sound_set_end_callback` | manual |  |
| `ma_sound_set_fade_in_milliseconds` | generated |  |
| `ma_sound_set_fade_in_pcm_frames` | generated |  |
| `ma_sound_set_fade_start_in_milliseconds` | generated |  |
| `ma_sound_set_fade_start_in_pcm_frames` | generated |  |
| `ma_sound_set_looping` | generated | host source |
| `ma_sound_set_max_distance` | generated |  |
| `ma_sound_set_max_gain` | generated |  |
| `ma_sound_set_min_distance` | generated |  |
| `ma_sound_set_min_gain` | generated |  |
| `ma_sound_set_pan` | generated |  |
| `ma_sound_set_pan_mode` | generated |  |
| `ma_sound_set_pinned_listener_index` | generated |  |
| `ma_sound_set_pitch` | generated |  |
| `ma_sound_set_position` | generated |  |
| `ma_sound_set_positioning` | generated |  |
| `ma_sound_set_rolloff` | generated |  |
| `ma_sound_set_spatialization_enabled` | generated |  |
| `ma_sound_set_start_time_in_milliseconds` | generated |  |
| `ma_sound_set_start_time_in_pcm_frames` | generated |  |
| `ma_sound_set_stop_time_in_milliseconds` | generated |  |
| `ma_sound_set_stop_time_in_pcm_frames` | generated |  |
| `ma_sound_set_stop_time_with_fade_in_milliseconds` | generated |  |
| `ma_sound_set_stop_time_with_fade_in_pcm_frames` | generated |  |
| `ma_sound_set_velocity` | generated |  |
| `ma_sound_set_volume` | generated |  |
| `ma_sound_start` | generated | host source |
| `ma_sound_stop` | generated | host source |
| `ma_sound_stop_with_fade_in_milliseconds` | generated |  |
| `ma_sound_stop_with_fade_in_pcm_frames` | generated |  |
| `ma_sound_uninit` | generated | host source |
| `ma_spatializer_config_init` | generated |  |
| `ma_spatializer_get_attenuation_model` | generated |  |
| `ma_spatializer_get_cone` | generated |  |
| `ma_spatializer_get_direction` | generated |  |
| `ma_spatializer_get_directional_attenuation_factor` | generated |  |
| `ma_spatializer_get_doppler_factor` | generated |  |
| `ma_spatializer_get_heap_size` | generated |  |
| `ma_spatializer_get_input_channels` | generated |  |
| `ma_spatializer_get_master_volume` | generated |  |
| `ma_spatializer_get_max_distance` | generated |  |
| `ma_spatializer_get_max_gain` | generated |  |
| `ma_spatializer_get_min_distance` | generated |  |
| `ma_spatializer_get_min_gain` | generated |  |
| `ma_spatializer_get_output_channels` | generated |  |
| `ma_spatializer_get_position` | generated |  |
| `ma_spatializer_get_positioning` | generated |  |
| `ma_spatializer_get_relative_position_and_direction` | generated |  |
| `ma_spatializer_get_rolloff` | generated |  |
| `ma_spatializer_get_velocity` | generated |  |
| `ma_spatializer_init` | generated |  |
| `ma_spatializer_init_preallocated` | manual |  |
| `ma_spatializer_listener_config_init` | generated |  |
| `ma_spatializer_listener_get_channel_map` | manual |  |
| `ma_spatializer_listener_get_cone` | generated |  |
| `ma_spatializer_listener_get_direction` | generated |  |
| `ma_spatializer_listener_get_heap_size` | generated |  |
| `ma_spatializer_listener_get_position` | generated |  |
| `ma_spatializer_listener_get_speed_of_sound` | generated |  |
| `ma_spatializer_listener_get_velocity` | generated |  |
| `ma_spatializer_listener_get_world_up` | generated |  |
| `ma_spatializer_listener_init` | generated |  |
| `ma_spatializer_listener_init_preallocated` | manual |  |
| `ma_spatializer_listener_is_enabled` | generated |  |
| `ma_spatializer_listener_set_cone` | generated |  |
| `ma_spatializer_listener_set_direction` | generated |  |
| `ma_spatializer_listener_set_enabled` | generated |  |
| `ma_spatializer_listener_set_position` | generated |  |
| `ma_spatializer_listener_set_speed_of_sound` | generated |  |
| `ma_spatializer_listener_set_velocity` | generated |  |
| `ma_spatializer_listener_set_world_up` | generated |  |
| `ma_spatializer_listener_uninit` | generated |  |
| `ma_spatializer_process_pcm_frames` | manual |  |
| `ma_spatializer_set_attenuation_model` | generated |  |
| `ma_spatializer_set_cone` | generated |  |
| `ma_spatializer_set_direction` | generated |  |
| `ma_spatializer_set_directional_attenuation_factor` | generated |  |
| `ma_spatializer_set_doppler_factor` | generated |  |
| `ma_spatializer_set_master_volume` | generated |  |
| `ma_spatializer_set_max_distance` | generated |  |
| `ma_spatializer_set_max_gain` | generated |  |
| `ma_spatializer_set_min_distance` | generated |  |
| `ma_spatializer_set_min_gain` | generated |  |
| `ma_spatializer_set_position` | generated |  |
| `ma_spatializer_set_positioning` | generated |  |
| `ma_spatializer_set_rolloff` | generated |  |
| `ma_spatializer_set_velocity` | generated |  |
| `ma_spatializer_uninit` | generated |  |
| `ma_spinlock_lock` | manual |  |
| `ma_spinlock_lock_noyield` | manual |  |
| `ma_spinlock_unlock` | manual |  |
| `ma_splitter_node_config_init` | generated |  |
| `ma_splitter_node_init` | generated |  |
| `ma_splitter_node_uninit` | generated |  |
| `ma_version` | generated |  |
| `ma_version_string` | generated | host source, Runner source |
| `ma_vfs_close` | manual | host source |
| `ma_vfs_info` | manual | host source |
| `ma_vfs_open` | manual | host source |
| `ma_vfs_open_and_read_file` | manual |  |
| `ma_vfs_open_w` | manual |  |
| `ma_vfs_read` | manual |  |
| `ma_vfs_seek` | manual |  |
| `ma_vfs_tell` | manual |  |
| `ma_vfs_write` | manual | host source |
| `ma_volume_db_to_linear` | generated |  |
| `ma_volume_linear_to_db` | generated |  |
| `ma_waveform_config_init` | generated | host source, Runner source |
| `ma_waveform_init` | generated | host source, Runner source |
| `ma_waveform_read_pcm_frames` | manual | host source, Runner source |
| `ma_waveform_seek_to_pcm_frame` | generated |  |
| `ma_waveform_set_amplitude` | generated |  |
| `ma_waveform_set_frequency` | generated | host source, Runner source |
| `ma_waveform_set_sample_rate` | generated |  |
| `ma_waveform_set_type` | generated |  |
| `ma_waveform_uninit` | generated | host source, Runner source |
