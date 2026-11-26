// ##### extgen :: Auto-generated file do not edit!! #####

// #####################################################################
// # Macros
// #####################################################################

// #####################################################################
// # Enums
// #####################################################################

// #####################################################################
// # Constructors
// #####################################################################

// #####################################################################
// # Codecs
// #####################################################################

// #####################################################################
// # Functions
// #####################################################################

/**
 * @param {String} _name
 * @param {Any} _args
 * @param {Id.Buffer} _buffer
 * @param {Real} _capacity
 * @returns {Any}
 */
function ima_native_call(_name, _args, _buffer, _capacity)
{
    var __available__ = __IMiniAudio_is_available();
    if (!__available__) return;

    var __decoders__ = __IMiniAudio_get_decoders();

    var __args_buffer__ = __ext_core_get_args_buffer();

    // param: _name, type: String
    if (!is_string(_name)) show_error($"{_GMFUNCTION_} :: _name expected string", true);
    buffer_write(__args_buffer__, buffer_u32, string_byte_length(_name));
    buffer_write(__args_buffer__, buffer_string, _name);

    // param: _args, type: Any

    __ext_core_buffer_marshal_value(__args_buffer__, _args);

    // param: _buffer, type: Buffer
    if (!buffer_exists(_buffer)) show_error($"{_GMFUNCTION_} :: _buffer expected Id.Buffer", true);
    __IMiniAudio_queue_buffer(buffer_get_address(_buffer), buffer_get_size(_buffer));

    // param: _capacity, type: UInt32
    if (!is_numeric(_capacity)) show_error($"{_GMFUNCTION_} :: _capacity expected number", true);
    buffer_write(__args_buffer__, buffer_u32, _capacity);

    var __ret_buffer__ = __ext_core_get_ret_buffer();

    var __return_value__ = __ima_native_call(buffer_get_address(__args_buffer__), buffer_tell(__args_buffer__), buffer_get_address(__ret_buffer__), buffer_get_size(__ret_buffer__));

    var __result__ = undefined;
    __result__ = __ext_core_buffer_unmarshal_value(__ret_buffer__, __decoders__);
    return __result__;
}

// Skipping function ima_native_shutdown (no wrapper is required)


/**
 * @param {Id.Buffer} _source
 * @param {Id.Buffer} _destination
 * @param {Real} _sourceOffset
 * @param {Real} _destinationOffset
 * @param {Real} _bytes
 * @returns {Real}
 */
function ima_native_copy(_source, _destination, _sourceOffset, _destinationOffset, _bytes)
{
    var __available__ = __IMiniAudio_is_available();
    if (!__available__) return;

    var __args_buffer__ = __ext_core_get_args_buffer();

    // param: _source, type: Buffer
    if (!buffer_exists(_source)) show_error($"{_GMFUNCTION_} :: _source expected Id.Buffer", true);
    __IMiniAudio_queue_buffer(buffer_get_address(_source), buffer_get_size(_source));

    // param: _destination, type: Buffer
    if (!buffer_exists(_destination)) show_error($"{_GMFUNCTION_} :: _destination expected Id.Buffer", true);
    __IMiniAudio_queue_buffer(buffer_get_address(_destination), buffer_get_size(_destination));

    // param: _sourceOffset, type: UInt32
    if (!is_numeric(_sourceOffset)) show_error($"{_GMFUNCTION_} :: _sourceOffset expected number", true);
    buffer_write(__args_buffer__, buffer_u32, _sourceOffset);

    // param: _destinationOffset, type: UInt32
    if (!is_numeric(_destinationOffset)) show_error($"{_GMFUNCTION_} :: _destinationOffset expected number", true);
    buffer_write(__args_buffer__, buffer_u32, _destinationOffset);

    // param: _bytes, type: UInt32
    if (!is_numeric(_bytes)) show_error($"{_GMFUNCTION_} :: _bytes expected number", true);
    buffer_write(__args_buffer__, buffer_u32, _bytes);

    var __return_value__ = __ima_native_copy(buffer_get_address(__args_buffer__), buffer_tell(__args_buffer__));

    return __return_value__;
}

/// @ignore
function __IMiniAudio_get_decoders()
{
    static __decoders__ = [];
    return __decoders__;
}
/// @ignore
function __IMiniAudio_is_available()
{
    static __available__ = extension_exists("IMiniAudio");
    return __available__;
}
