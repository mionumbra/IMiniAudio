// ##### extgen :: Auto-generated file do not edit!! #####

#include "IMiniAudioInternal_native.h"
#include "IMiniAudioInternal_exports.h"

using namespace gm_structs;
using namespace gm::wire::codec;

static std::queue<gm::wire::GMBuffer> __buffer_queue;

// Internal function used for queueing buffers to native code
GMEXPORT double __EXT_NATIVE__IMiniAudio_queue_buffer(char* __arg_buffer, double __arg_buffer_length)
{
    gm::wire::GMBuffer __buff{__arg_buffer, static_cast<uint64_t>(__arg_buffer_length)};
    __buffer_queue.push(__buff);

    return 1.0;
}

GMEXPORT double __EXT_NATIVE__ima_native_call(char* __arg_buffer, double __arg_buffer_length, char* __ret_buffer, double __ret_buffer_length)
{
    gm::byteio::BufferReader __br{__arg_buffer, static_cast<size_t>(__arg_buffer_length)};

    // field: name, type: String
    std::string_view name = gm::wire::codec::readValue<std::string_view>(__br);

    // field: args, type: Any
    gm::wire::GMValue args = gm::wire::codec::readValue<gm::wire::GMValue>(__br);

    // field: buffer, type: Buffer
    gm::wire::GMBuffer buffer = __buffer_queue.front();
    __buffer_queue.pop();

    // field: capacity, type: UInt32
    std::uint32_t capacity = gm::wire::codec::readValue<std::uint32_t>(__br);

    auto&& __result = ima_native_call(name, args, buffer, capacity);
    gm::byteio::BufferWriter __bw{__ret_buffer, static_cast<size_t>(__ret_buffer_length)};

    // return: __result, type: Any
    gm::wire::codec::writeValue(__bw, __result);
    return 0;
}

GMEXPORT double __EXT_NATIVE__ima_native_shutdown()
{
    ima_native_shutdown();
    return 0;
}

GMEXPORT double __EXT_NATIVE__ima_native_copy(char* __arg_buffer, double __arg_buffer_length)
{
    gm::byteio::BufferReader __br{__arg_buffer, static_cast<size_t>(__arg_buffer_length)};

    // field: source, type: Buffer
    gm::wire::GMBuffer source = __buffer_queue.front();
    __buffer_queue.pop();

    // field: destination, type: Buffer
    gm::wire::GMBuffer destination = __buffer_queue.front();
    __buffer_queue.pop();

    // field: sourceOffset, type: UInt32
    std::uint32_t sourceOffset = gm::wire::codec::readValue<std::uint32_t>(__br);

    // field: destinationOffset, type: UInt32
    std::uint32_t destinationOffset = gm::wire::codec::readValue<std::uint32_t>(__br);

    // field: bytes, type: UInt32
    std::uint32_t bytes = gm::wire::codec::readValue<std::uint32_t>(__br);

    auto&& __result = ima_native_copy(source, destination, sourceOffset, destinationOffset, bytes);
    return static_cast<double>(__result);
}

