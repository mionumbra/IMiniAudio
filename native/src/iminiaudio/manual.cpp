#include "codecs.generated.hpp"
#include "device.hpp"
#include "android.hpp"
#include <cstring>
namespace ima {
static Buffer pcm(Call& c,const Value& v,ma_uint64 frames,ma_format format,ma_uint32 channels,bool nullable=false) {
    auto width=ma_get_bytes_per_sample(format); if(!width || !channels) throw BindingError("Unknown PCM format or channel count");
    auto b=c.buffer(v,checked_bytes(frames,channels,width),nullable);
    auto alignment=width==3?1:width;
    if(b.data && reinterpret_cast<std::uintptr_t>(b.data)%alignment) throw BindingError("PCM offset is not sample-aligned");
    return b;
}
static std::vector<ma_channel> channel_map(const Value& value) {
    std::vector<ma_channel> result;if(value.null())return result;
    if(value.array().size()>MA_MAX_CHANNELS)throw BindingError("Channel map exceeds maximum");
    for(const auto& v:value.array())result.push_back(v.number<ma_channel>());return result;
}
Value capabilities() {
    return Value::Object{{"miniaudioVersion",ma_version_string()},{"abiVersion",1},{"vorbis",true},{"wav",true},{"flac",true},{"mp3",true},{"wavEncoding",true},{"synchronousGmlCallbacks",false},{"handleGeneration",true},{"publicFunctionCount",931},{"nativeProviderAbi",1},{"maxDevicePage",16},{"maxReturnBytes",1048576}};
}
Value manual_call(Call& c,std::string_view name,bool& handled) {
    handled=true;
    if(name=="ima_android_recording_permission")return android_recording_permission(false);
    if(name=="ima_android_request_recording_permission")return android_recording_permission(true);
    if(name=="ima_platform_state") {c.runtime.lifecycle(c.arg(0).number<std::uint32_t>());return {};}
    if(name=="ma_device_start" || name=="ma_device_stop" || name=="ma_engine_start" || name=="ma_engine_stop")return c.runtime.request_running(c.arg(0).number<Handle>(),name=="ma_device_start" || name=="ma_engine_start");
    if(name=="ma_device_set_master_volume" || name=="ma_device_set_master_volume_db") {
        auto volume=c.arg(1).number<float>();if(name=="ma_device_set_master_volume_db")volume=ma_volume_db_to_linear(volume);return c.runtime.set_master_volume(c.arg(0).number<Handle>(),volume);
    }
    if(name=="ima_get_capabilities") return capabilities();
    if(name=="ima_shutdown") {c.runtime.shutdown();return {};}
    if(name=="ima_debug_live_handles") return c.runtime.registry.live_count();
    if(name=="ima_handle_free") {auto h=c.arg(0).number<Handle>();auto& entry=c.runtime.registry.inspect(h);if(entry.type==typeid(View) && static_cast<View*>(entry.pointer)->leased)throw BindingError("Release this memory through commit or unmap");c.runtime.registry.release(h);return {};}
    if(name=="ima_handle_release_view") {c.runtime.registry.release_view(c.arg(0).number<Handle>());return {};}
    if(name=="ima_update") {
        Value::Array values; Event event;
        const auto limit=c.args.empty()?256:c.arg(0).number<std::uint32_t>();
        if(limit>1024) throw BindingError("Event batch limit exceeds 1024");
        while(values.size()<limit && c.runtime.events.pop(event)) values.push_back(Value::Object{{"kind",event.kind},{"object",event.object},{"token",event.token},{"frames",event.frames},{"message",std::string(event.message)}});
        return Value::Object{{"events",std::move(values)},{"dropped",c.runtime.events.dropped()}};
    }
    if(name=="ima_memory_alloc") {auto h=c.adopt<Memory>(std::make_unique<Memory>(c.arg(0).number<std::size_t>()),{});return h;}
    if(name=="ima_memory_free") {c.pointer<Memory>(c.arg(0));c.runtime.registry.release(c.arg(0).number<Handle>());return {};}

    if(name=="ma_malloc" || name=="ma_calloc" || name=="ma_aligned_malloc") {
        auto size=c.arg(0).number<std::size_t>();size_t alignment=16;
        if(name=="ma_calloc")size=checked_bytes(size,c.arg(1).number<std::size_t>(),1);
        if(name=="ma_aligned_malloc")alignment=c.arg(1).number<size_t>();
        return c.adopt<Memory>(std::make_unique<Memory>(size,alignment),{});
    }
    if(name=="ma_free" || name=="ma_aligned_free") {if(!c.arg(0).null()){c.pointer<Memory>(c.arg(0));c.runtime.registry.release(c.arg(0).number<Handle>());}return {};}
    if(name=="ma_realloc") {
        auto size=c.arg(1).number<size_t>();if(c.arg(0).null())return c.adopt<Memory>(std::make_unique<Memory>(size),{});
        auto old=c.pointer<Memory>(c.arg(0));auto replacement=std::make_unique<Memory>(size);std::memcpy(replacement->bytes.data(),old->bytes.data(),std::min(size,old->bytes.size()));
        c.runtime.registry.release(c.arg(0).number<Handle>());c.dependencies.clear();return c.adopt<Memory>(std::move(replacement),{});
    }
    if(name=="ima_memory_read" || name=="ima_memory_write" || name=="ima_memory_size") {
        auto h=c.arg(0).number<Handle>();auto& entry=c.runtime.registry.inspect(h);std::byte* data=nullptr;size_t size=0;bool writable=true;
        if(entry.type==typeid(Memory)) {auto memory=c.pointer<Memory>(c.arg(0));data=memory->bytes.data();size=memory->bytes.size();}
        else {auto view=c.pointer<View>(c.arg(0));data=static_cast<std::byte*>(view->pointer);size=view->bytes;writable=view->writable;}
        if(name=="ima_memory_size")return size;
        auto offset=c.arg(1).number<size_t>();auto count=c.arg(3).number<size_t>();auto b=c.buffer(c.arg(2),count);
        if(offset>size || count>size-offset)throw BindingError("Native memory slice exceeds allocation");
        if(name=="ima_memory_write" && !writable)throw BindingError("Native view is read-only");
        if(count){if(name=="ima_memory_read")std::memcpy(b.data,data+offset,count);else std::memcpy(data+offset,b.data,count);}return count;
    }
    if(name=="ma_decoder_init_memory") {
        auto size=c.arg(1).number<std::size_t>();auto input=c.buffer(c.arg(0),size);
        auto memory=copy_bytes(input.data,size);c.retained.push_back(memory);
        auto config=c.config<ma_decoder_config>(c.arg(2)); auto decoder=std::make_unique<ma_decoder>();
        auto result=ma_decoder_init_memory(memory->data(),memory->size(),config,decoder.get());Handle handle=0;
        if(result==MA_SUCCESS) {handle=c.adopt<ma_decoder>(std::move(decoder),[](ma_decoder* p){ma_decoder_uninit(p);});c.runtime.registry.inspect(handle).capabilities=1;}
        return status(result,"decoder",handle);
    }
    if(name=="ma_waveform_read_pcm_frames") {
        auto p=c.pointer<ma_waveform>(c.arg(0));auto count=c.arg(2).number<ma_uint64>();
        auto b=pcm(c,c.arg(1),count,p->config.format,p->config.channels);ma_uint64 read=0;
        auto result=ma_waveform_read_pcm_frames(p,b.data,count,&read);return status(result,"framesRead",read);
    }
    if(name=="ma_noise_read_pcm_frames") {
        auto p=c.pointer<ma_noise>(c.arg(0));auto count=c.arg(2).number<ma_uint64>();
        auto b=pcm(c,c.arg(1),count,p->config.format,p->config.channels);ma_uint64 read=0;
        auto result=ma_noise_read_pcm_frames(p,b.data,count,&read);return status(result,"framesRead",read);
    }
    if(name=="ma_decoder_read_pcm_frames") {
        auto p=c.pointer<ma_decoder>(c.arg(0));auto count=c.arg(2).number<ma_uint64>();
        auto b=pcm(c,c.arg(1),count,p->outputFormat,p->outputChannels);ma_uint64 read=0;
        auto result=ma_decoder_read_pcm_frames(p,b.data,count,&read);return status(result,"framesRead",read);
    }
    if(name=="ma_engine_read_pcm_frames") {
        auto p=c.pointer<ma_engine>(c.arg(0));auto count=c.arg(2).number<ma_uint64>();
        auto b=pcm(c,c.arg(1),count,ma_format_f32,ma_engine_get_channels(p));ma_uint64 read=0;
        auto result=ma_engine_read_pcm_frames(p,b.data,count,&read);return status(result,"framesRead",read);
    }
    if(name=="ma_encoder_write_pcm_frames") {
        auto p=c.pointer<ma_encoder>(c.arg(0));auto count=c.arg(2).number<ma_uint64>();
        auto b=pcm(c,c.arg(1),count,p->config.format,p->config.channels);ma_uint64 written=0;
        auto result=ma_encoder_write_pcm_frames(p,b.data,count,&written);return status(result,"framesWritten",written);
    }

    if(name=="ima_pcm_queue_create") {
        auto format=c.arg(0).number<ma_format>();auto channels=c.arg(1).number<ma_uint32>();auto capacity=c.arg(2).number<ma_uint64>();
        if(channels>MA_MAX_CHANNELS) throw BindingError("Channel count exceeds MA_MAX_CHANNELS");
        return c.adopt<QueueState>(std::make_unique<QueueState>(format,channels,capacity),{});
    }
    if(name=="ima_pcm_queue_free") {c.pointer<QueueState>(c.arg(0));c.runtime.registry.release(c.arg(0).number<Handle>());return {};}
    if(name=="ima_pcm_queue_write" || name=="ima_pcm_queue_read") {
        auto p=c.pointer<QueueState>(c.arg(0));bool write=name=="ima_pcm_queue_write";
        if((write && p->writers) || (!write && p->readers)) throw BindingError("PCM queue endpoint is bound to a device");
        auto count=c.arg(2).number<ma_uint64>();auto b=pcm(c,c.arg(1),count,p->format,p->channels);
        auto transferred=write?p->queue.write(b.data,count):p->queue.read(b.data,count,false);return transferred;
    }
    if(name=="ima_pcm_queue_stats") {
        auto p=c.pointer<QueueState>(c.arg(0));return Value::Object{{"availableRead",p->queue.available_read()},{"capacity",p->queue.capacity()},{"droppedFrames",p->queue.dropped_frames()},{"underrunFrames",p->queue.underrun_frames()}};
    }
    if(name=="ma_context_init") {
        std::vector<ma_backend> backends;
        if(!c.arg(0).null()) for(const auto& v:c.arg(0).array()) backends.push_back(v.number<ma_backend>());
        auto config=c.config<ma_context_config>(c.arg(1));auto context=std::make_unique<ma_context>();
        auto result=ma_context_init(backends.empty()?nullptr:backends.data(),static_cast<ma_uint32>(backends.size()),config,context.get());Handle h=0;
        if(result==MA_SUCCESS) h=c.adopt<ma_context>(std::move(context),[](ma_context* p){ma_context_uninit(p);});return status(result,"context",h);
    }
    if(name=="ma_device_init") {
        auto context=c.pointer<ma_context>(c.arg(0),true);auto config=c.config<ma_device_config>(c.arg(1));
        if(!config) throw BindingError("Device config is required");
        auto state=std::make_shared<DeviceState>();state->events=&c.runtime.events;
        state->playback=c.pointer<QueueState>(c.arg(2),true);state->capture=c.pointer<QueueState>(c.arg(3),true);
        bool queues=state->playback || state->capture;
        if(queues) {
            if(config->dataCallback || config->notificationCallback || config->pUserData) throw BindingError("Queue devices cannot also use provider callbacks");
            if(state->playback) {
                if(state->playback->readers) throw BindingError("Playback queue already has a device reader");
                config->playback.format=state->playback->format;config->playback.channels=state->playback->channels;
            }
            if(state->capture) {
                if(state->capture->writers) throw BindingError("Capture queue already has a device writer");
                config->capture.format=state->capture->format;config->capture.channels=state->capture->channels;
            }
            config->dataCallback=device_data;config->notificationCallback=device_notification;config->pUserData=state.get();c.retained.push_back(state);
        }
        auto device=std::make_unique<ma_device>();auto result=ma_device_init(context,config,device.get());Handle h=0;
        if(result==MA_SUCCESS) {
            if(queues) {if(state->playback)++state->playback->readers;if(state->capture)++state->capture->writers;}
            h=c.adopt<ma_device>(std::move(device),[state,queues](ma_device* p){ma_device_uninit(p);if(queues){if(state->playback)--state->playback->readers;if(state->capture)--state->capture->writers;}});state->handle=h;
        }
        return status(result,"device",h);
    }
    if(name=="ma_get_enabled_backends") {
        ma_backend backends[32]{};size_t count=0;auto result=ma_get_enabled_backends(backends,32,&count);Value::Array values;
        for(size_t i=0;i<count && i<32;++i) values.push_back(Value::Object{{"backend",backends[i]},{"name",ma_get_backend_name(backends[i])}});
        return status(result,"backends",std::move(values));
    }
    if(name=="ma_context_get_devices") {
        auto context=c.pointer<ma_context>(c.arg(0));ma_device_info* playback=nullptr;ma_device_info* capture=nullptr;ma_uint32 pc=0,cc=0;
        auto result=ma_context_get_devices(context,&playback,&pc,&capture,&cc);
        auto offset=c.arg(1).null()?0:c.arg(1).number<ma_uint32>();auto limit=c.arg(2).null()?16:c.arg(2).number<ma_uint32>();if(limit>16)throw BindingError("Device page limit exceeds 16");
        auto copy=[&](ma_device_info* infos,ma_uint32 count) {
            Value::Array list;
            for(ma_uint32 i=offset;i<count && i-offset<limit;++i) {
                auto id=std::make_unique<ma_device_id>(infos[i].id);auto h=c.runtime.registry.own<ma_device_id>(std::move(id),{c.arg(0).number<Handle>()});
                list.push_back(Value::Object{{"id",h},{"name",infos[i].name},{"isDefault",infos[i].isDefault}});
            }return list;
        };
        return Value::Object{{"result",result},{"playback",copy(playback,pc)},{"capture",copy(capture,cc)},{"playbackTotal",pc},{"captureTotal",cc},{"offset",offset}};
    }
    if(name=="ma_sound_set_end_callback") {
        auto p=c.pointer<ma_sound>(c.arg(0));auto h=c.arg(0).number<Handle>();auto& entry=c.runtime.registry.inspect(h);
        auto& attachment=entry.attachments["soundEnd"];
        if(!attachment) {
            if(ma_sound_is_playing(p))throw BindingError("Install the end callback before starting the sound");
            auto state=std::make_shared<SoundEndState>();state->events=&c.runtime.events;state->handle=h;attachment=state;ma_sound_set_end_callback(p,sound_end,state.get());
        }
        std::static_pointer_cast<SoundEndState>(attachment)->token.store(c.arg(1).number<std::uint64_t>(),std::memory_order_relaxed);return MA_SUCCESS;
    }
    if(name=="ma_node_attach_output_bus") {
        auto node=c.polymorphic(c.arg(0),2);auto other=c.polymorphic(c.arg(2),2);auto owner=c.arg(0).number<Handle>();auto target=c.arg(2).number<Handle>();auto bus=c.arg(1).number<ma_uint32>();
        c.runtime.registry.check_link(owner,target);auto result=ma_node_attach_output_bus(node,bus,other,c.arg(3).number<ma_uint32>());
        if(result==MA_SUCCESS)c.runtime.registry.set_link(owner,"bus"+std::to_string(bus),target);return result;
    }
    if(name=="ma_node_detach_output_bus" || name=="ma_node_detach_all_output_buses") {
        auto node=c.polymorphic(c.arg(0),2);auto h=c.arg(0).number<Handle>();
        if(name=="ma_node_detach_all_output_buses") {auto result=ma_node_detach_all_output_buses(node);if(result==MA_SUCCESS)c.runtime.registry.inspect(h).links.clear();return result;}
        auto bus=c.arg(1).number<ma_uint32>();auto result=ma_node_detach_output_bus(node,bus);if(result==MA_SUCCESS)c.runtime.registry.set_link(h,"bus"+std::to_string(bus),0);return result;
    }
    if(name=="ma_data_source_set_next" || name=="ma_data_source_set_current") {
        auto source=c.polymorphic(c.arg(0),1);auto next=c.polymorphic(c.arg(1),1,true);auto h=c.arg(0).number<Handle>();auto target=c.arg(1).null()?0:c.arg(1).number<Handle>();
        c.runtime.registry.check_link(h,target);bool current=name=="ma_data_source_set_current";auto result=current?ma_data_source_set_current(source,next):ma_data_source_set_next(source,next);
        if(result==MA_SUCCESS)c.runtime.registry.set_link(h,current?"current":"next",target);return result;
    }
    if(name=="ma_data_source_read_pcm_frames") {
        auto source=c.polymorphic(c.arg(0),1);ma_format format{};ma_uint32 channels=0;auto result=ma_data_source_get_data_format(source,&format,&channels,nullptr,nullptr,0);
        if(result!=MA_SUCCESS)return status(result,"framesRead",0);
        auto count=c.arg(2).number<ma_uint64>();auto b=pcm(c,c.arg(1),count,format,channels);ma_uint64 read=0;result=ma_data_source_read_pcm_frames(source,b.data,count,&read);return status(result,"framesRead",read);
    }
    if(name=="ma_node_graph_read_pcm_frames") {
        auto graph=c.pointer<ma_node_graph>(c.arg(0));auto count=c.arg(2).number<ma_uint64>();auto b=pcm(c,c.arg(1),count,ma_format_f32,ma_node_graph_get_channels(graph));ma_uint64 read=0;
        auto result=ma_node_graph_read_pcm_frames(graph,b.data,count,&read);return status(result,"framesRead",read);
    }

    if(name=="ma_data_source_init" || name=="ma_node_init") {
        if(name=="ma_data_source_init") {
            auto config=c.config<ma_data_source_config>(c.arg(0));auto source=std::make_unique<ma_data_source_base>();auto result=ma_data_source_init(config,source.get());Handle h=0;
            if(result==MA_SUCCESS){h=c.adopt<ma_data_source_base>(std::move(source),[](ma_data_source_base* p){ma_data_source_uninit(p);});c.runtime.registry.inspect(h).capabilities=1;}return status(result,"dataSource",h);
        }
        auto graph=c.pointer<ma_node_graph>(c.arg(0));auto config=c.config<ma_node_config>(c.arg(1));auto node=std::make_unique<ma_node_base>();auto result=ma_node_init(graph,config,nullptr,node.get());Handle h=0;
        if(result==MA_SUCCESS){h=c.adopt<ma_node_base>(std::move(node),[](ma_node_base* p){ma_node_uninit(p,nullptr);});c.runtime.registry.inspect(h).capabilities=2;}return status(result,"node",h);
    }
    if(name=="ma_data_source_uninit" || name=="ma_node_uninit") {
        auto capability=name=="ma_data_source_uninit"?1:2;c.polymorphic(c.arg(0),capability);c.runtime.registry.release(c.arg(0).number<Handle>());return {};
    }
    if(name=="ma_channel_converter_config_init") {
        auto format=c.arg(0).number<ma_format>();auto in=c.arg(1).number<ma_uint32>();auto out=c.arg(3).number<ma_uint32>();
        if(!in || !out || in>MA_MAX_CHANNELS || out>MA_MAX_CHANNELS)throw BindingError("Invalid channel counts");
        auto config=ma_channel_converter_config_init(format,in,nullptr,out,nullptr,c.arg(5).number<ma_channel_mix_mode>());auto v=Codec<ma_channel_converter_config>::write(c,config);
        auto& object=std::get<Value::Object>(v.data);object["pChannelMapIn"]=c.arg(2);object["pChannelMapOut"]=c.arg(4);return v;
    }
    if(name=="ma_log_callback_init") return Value::Object{{"onLog",c.arg(0)},{"pUserData",c.arg(1)}};
    if(name=="ma_data_source_node_config_init") {
        auto source=c.polymorphic(c.arg(0),1);auto config=ma_data_source_node_config_init(source);auto result=Codec<ma_data_source_node_config>::write(c,config);std::get<Value::Object>(result.data)["pDataSource"]=c.arg(0);return result;
    }
    if(name=="ma_gainer_set_gains") {
        auto p=c.pointer<ma_gainer>(c.arg(0));const auto& values=c.arg(1).array();if(values.size()!=p->config.channels)throw BindingError("Gain array must match the channel count");std::vector<float> gains;for(const auto& v:values)gains.push_back(v.number<float>());return ma_gainer_set_gains(p,gains.data());
    }
    if(name=="ma_spatializer_process_pcm_frames") {
        auto p=c.pointer<ma_spatializer>(c.arg(0));auto listener=c.pointer<ma_spatializer_listener>(c.arg(1));auto count=c.arg(4).number<ma_uint64>();
        auto output=pcm(c,c.arg(2),count,ma_format_f32,p->channelsOut);auto input=pcm(c,c.arg(3),count,ma_format_f32,p->channelsIn);return ma_spatializer_process_pcm_frames(p,listener,output.data,input.data,count);
    }

    if(name=="ma_async_notification_poll_init") {
        auto notification=std::make_unique<ma_async_notification_poll>();auto result=ma_async_notification_poll_init(notification.get());Handle h=0;
        if(result==MA_SUCCESS){h=c.adopt<ma_async_notification_poll>(std::move(notification),{});c.runtime.registry.inspect(h).capabilities=16;}return status(result,"notificationPoll",h);
    }
    if(name=="ma_async_notification_signal")return ma_async_notification_signal(c.polymorphic(c.arg(0),16));
    if(name=="ima_spinlock_create")return c.adopt<ma_spinlock>(std::make_unique<ma_spinlock>(0),{});
    if(name=="ma_spinlock_lock" || name=="ma_spinlock_lock_noyield" || name=="ma_spinlock_unlock") {
        auto spin=c.pointer<ma_spinlock>(c.arg(0));if(name=="ma_spinlock_unlock")return ma_spinlock_unlock(spin);if(name=="ma_spinlock_lock_noyield")return ma_spinlock_lock_noyield(spin);return ma_spinlock_lock(spin);
    }
    if(name=="ma_data_source_get_next_callback") {
        auto source=c.polymorphic(c.arg(0),1);auto pointer=ma_data_source_get_next_callback(source);if(!pointer)return Value();
        return c.adopt<NativeCallback<ma_data_source_get_next_proc>>(std::make_unique<NativeCallback<ma_data_source_get_next_proc>>(NativeCallback<ma_data_source_get_next_proc>{pointer}),{});
    }
    if(name=="ma_device_init_ex") {
        std::vector<ma_backend> backends;if(!c.arg(0).null())for(const auto& b:c.arg(0).array())backends.push_back(b.number<ma_backend>());
        auto contextConfig=c.config<ma_context_config>(c.arg(1));auto config=c.config<ma_device_config>(c.arg(2));auto device=std::make_unique<ma_device>();
        auto result=ma_device_init_ex(backends.empty()?nullptr:backends.data(),static_cast<ma_uint32>(backends.size()),contextConfig,config,device.get());Handle h=0;
        if(result==MA_SUCCESS)h=c.adopt<ma_device>(std::move(device),[](ma_device* p){ma_device_uninit(p);});return status(result,"device",h);
    }
    if(name=="ma_device_get_name") {
        auto device=c.pointer<ma_device>(c.arg(0));char text[1024]{};size_t length=0;auto result=ma_device_get_name(device,c.arg(1).number<ma_device_type>(),text,sizeof(text),&length);return Value::Object{{"result",result},{"name",text},{"length",length}};
    }
    if(name=="ma_device_get_info") {
        auto device=c.pointer<ma_device>(c.arg(0));ma_device_info info{};auto result=ma_device_get_info(device,c.arg(1).number<ma_device_type>(),&info);Handle id=0;
        if(result==MA_SUCCESS)id=c.adopt<ma_device_id>(std::make_unique<ma_device_id>(info.id),{});
        Value::Array formats;for(ma_uint32 i=0;i<info.nativeDataFormatCount && i<64;++i)formats.push_back(Value::Object{{"format",info.nativeDataFormats[i].format},{"channels",info.nativeDataFormats[i].channels},{"sampleRate",info.nativeDataFormats[i].sampleRate},{"flags",info.nativeDataFormats[i].flags}});
        return Value::Object{{"result",result},{"id",id},{"name",info.name},{"isDefault",info.isDefault},{"nativeDataFormats",std::move(formats)}};
    }
    if(name=="ma_device_handle_backend_data_callback") {
        auto device=c.pointer<ma_device>(c.arg(0));if(ma_device_is_started(device))throw BindingError("Backend callback cannot be injected while device is running");auto count=c.arg(3).number<ma_uint32>();
        auto output=c.arg(1).null()?Buffer{nullptr,0}:pcm(c,c.arg(1),count,device->playback.internalFormat,device->playback.internalChannels);
        auto input=c.arg(2).null()?Buffer{nullptr,0}:pcm(c,c.arg(2),count,device->capture.internalFormat,device->capture.internalChannels);return ma_device_handle_backend_data_callback(device,output.data,input.data,count);
    }
    if(name=="ma_job_init") {
        auto object=std::make_unique<ma_job>(ma_job_init(c.arg(0).number<ma_uint16>()));return c.adopt<ma_job>(std::move(object),{});
    }
    if(name=="ma_job_queue_next") {
        auto queue=c.pointer<ma_job_queue>(c.arg(0));auto job=std::make_unique<ma_job>();auto result=ma_job_queue_next(queue,job.get());Handle h=0;if(result==MA_SUCCESS)h=c.adopt<ma_job>(std::move(job),{});return status(result,"job",h);
    }
    #include "format.generated.inc"
    #include "preallocated.generated.inc"
    #include "pcm.generated.inc"
    #include "samples.generated.inc"
    #include "channels.generated.inc"
    auto logged=logging_call(c,name,handled);if(handled)return logged;
    auto advanced=advanced_call(c,name,handled);if(handled)return advanced;
    auto controlled=control_call(c,name,handled);if(handled)return controlled;
    auto stored=storage_call(c,name,handled);if(handled)return stored;
    handled=false;return {};
}
}
