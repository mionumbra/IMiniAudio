#pragma once
#include "runtime.hpp"
namespace ima {
struct QueueState {
    ma_format format;
    ma_uint32 channels;
    unsigned readers=0,writers=0;
    PcmQueue queue;
    QueueState(ma_format f,ma_uint32 ch,ma_uint64 cap):format(f),channels(ch),queue(cap,ch,ma_get_bytes_per_sample(f)){}
};
struct DeviceState {
    QueueState* playback=nullptr;
    QueueState* capture=nullptr;
    EventQueue* events=nullptr;
    std::atomic<Handle> handle{0};
};
inline void device_data(ma_device* device,void* output,const void* input,ma_uint32 frames) noexcept {
    auto state=static_cast<DeviceState*>(device->pUserData);
    if(output) {
        ma_uint64 read=0;if(state->playback) read=state->playback->queue.read(output,frames,false);
        if(read<frames) ma_silence_pcm_frames(static_cast<std::byte*>(output)+read*ma_get_bytes_per_frame(device->playback.format,device->playback.channels),frames-read,device->playback.format,device->playback.channels);
    }
    if(input && state->capture) state->capture->queue.write(input,frames);
}
inline void device_notification(const ma_device_notification* notification) noexcept {
    auto state=static_cast<DeviceState*>(notification->pDevice->pUserData);
    Event event;event.kind=2;event.object=state->handle.load(std::memory_order_relaxed);if(!event.object)return;event.token=notification->type;state->events->push(event);
}
struct SoundEndState { EventQueue* events;Handle handle;std::atomic<std::uint64_t> token{0}; };
inline void sound_end(void* userdata,ma_sound*) noexcept {
    auto state=static_cast<SoundEndState*>(userdata);Event event;event.kind=1;event.object=state->handle;event.token=state->token.load(std::memory_order_relaxed);state->events->push(event);
}
}
