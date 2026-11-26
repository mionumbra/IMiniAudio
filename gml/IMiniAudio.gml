// Handwritten facade support. tools/generate_gml.py appends the public bindings.
/// @desc           引用缓冲区中的一段数据；扩展同步调用期间须保持缓冲区存活。
/// @arg    {Buffer} buffer GameMaker 缓冲区。
/// @arg    {Real}   offset 字节偏移。
function ima_buffer(_buffer, _offset = 0) {
	if (!buffer_exists(_buffer)) then throw({ name: "IMiniAudioBindingError", message: "Invalid GameMaker buffer" });
	return({ __imaBuffer: _buffer, offset: _offset });
};

function __ima_pack(_value, _buffers, _depth = 0) {
	if (_depth > 32) then throw({ name: "IMiniAudioBindingError", message: "Argument nesting exceeds 32" });
	if (is_array(_value)) {
		var _count = (array_length(_value));
		if (_count > 65535) then throw({ name: "IMiniAudioBindingError", message: "Array exceeds wire limit" });
		var _result = (array_create(_count));
		for(var _i = 0; _i < _count; ++ _i) (_result[@ _i]) = (__ima_pack((_value[_i]), _buffers, _depth + 1));
		return(_result);
	};
	if (is_struct(_value)) {
		if (variable_struct_exists(_value, "__imaBuffer")) {
			var _buffer = (_value.__imaBuffer), _index = (array_length(_buffers));
			if (!buffer_exists(_buffer)) then throw({ name: "IMiniAudioBindingError", message: "Expired GameMaker buffer" });
			for(var _i = 0; _i < _index; ++ _i) if ((_buffers[_i]) == _buffer) then return({ buffer: _i, offset: (_value.offset) });
			array_push(_buffers, _buffer);
			return({ buffer: _index, offset: (_value.offset) });
		};
		var _names = (variable_struct_get_names(_value)), _count = (array_length(_names));
		if (_count > 65535) then throw({ name: "IMiniAudioBindingError", message: "Struct exceeds wire limit" });
		var _result = {};
		for(var _i = 0; _i < _count; ++ _i) {
			var _key = (_names[_i]);
			(_result[$ _key]) = (__ima_pack((_value[$ _key]), _buffers, _depth + 1));
		};
		return(_result);
	};
	if (is_method(_value)) then throw({ name: "IMiniAudioBindingError", message: "Synchronous callbacks require a compiled native provider" });
	return(_value);
};

function __ima_call(_name, _args) {
	if (!extension_exists("IMiniAudio")) then throw({ name: "IMiniAudioBindingError", message: "IMiniAudio extension is unavailable" });
	var _buffers = [], _packed = (__ima_pack(_args, _buffers));
	var _returnBuffer = (__ext_core_get_ret_buffer()), _capacity = (buffer_get_size(_returnBuffer));
	if (_capacity < 65536) {
		_capacity = 65536;
		__ext_core_get_ret_buffer(_capacity);
	};
	static _transport = (buffer_create(16, buffer_grow, 1));
	var _segments = [], _size = 0, _count = (array_length(_buffers));
	for(var _i = 0; _i < _count; ++ _i) {
		var _bytes = (buffer_get_size(_buffers[_i]));
		_size = ((ceil(_size / 16)) * 16);
		array_push(_segments, [ _size, _bytes ]);
		_size += _bytes;
	};
	if (_size > 536870912) then throw({ name: "IMiniAudioBindingError", message: "Transport exceeds 512 MiB; use file APIs for large sources" });
	var _target = _transport;
	if (_count == 1) {
		_target = (_buffers[0]);
	} else {
		if (_size > (buffer_get_size(_transport))) then buffer_resize(_transport, _size);
		for(var _i = 0; _i < _count; ++ _i) {
			if ((ima_native_copy((_buffers[_i]), _transport, 0, (_segments[_i][0]), (_segments[_i][1]))) != 0) then throw({ name: "IMiniAudioBindingError", message: "Input buffer transfer failed" });
		};
	};
	var _envelope = { values: _packed, segments: _segments };
	var _result = (ima_native_call(_name, _envelope, _target, _capacity));
	if (_count > 1) {
		for(var _i = 0; _i < _count; ++ _i) {
			if ((ima_native_copy(_transport, (_buffers[_i]), (_segments[_i][0]), 0, (_segments[_i][1]))) != 0) then throw({ name: "IMiniAudioBindingError", message: "Output buffer transfer failed" });
		};
	};
	if (!_result.ok) then throw({ name: "IMiniAudioBindingError", message: (_result.error.message), api: _name });
	return(_result.value);
};

function ima_get_capabilities() { return(__ima_call("ima_get_capabilities", [])); };
function ima_shutdown() { __ima_call("ima_shutdown", []); };
function ima_update(_limit = 256) { return(__ima_call("ima_update", [ _limit ])); };
function ima_memory_alloc(_bytes) { return(__ima_call("ima_memory_alloc", [ _bytes ])); };
function ima_memory_free(_handle) { __ima_call("ima_memory_free", [ _handle ]); };
function ima_handle_release_view(_handle) { __ima_call("ima_handle_release_view", [ _handle ]); };

function ima_pcm_queue_create(_format, _channels, _capacity) { return(__ima_call("ima_pcm_queue_create", [ _format, _channels, _capacity ])); };
function ima_pcm_queue_free(_queue) { __ima_call("ima_pcm_queue_free", [ _queue ]); };
function ima_pcm_queue_write(_queue, _buffer, _frames) { return(__ima_call("ima_pcm_queue_write", [ _queue, _buffer, _frames ])); };
function ima_pcm_queue_read(_queue, _buffer, _frames) { return(__ima_call("ima_pcm_queue_read", [ _queue, _buffer, _frames ])); };
function ima_pcm_queue_stats(_queue) { return(__ima_call("ima_pcm_queue_stats", [ _queue ])); };

function ima_handle_free(_handle) { __ima_call("ima_handle_free", [ _handle ]); };

function ima_memory_read(_memory, _offset, _buffer, _bytes) { return(__ima_call("ima_memory_read", [ _memory, _offset, _buffer, _bytes ])); };
function ima_memory_write(_memory, _offset, _buffer, _bytes) { return(__ima_call("ima_memory_write", [ _memory, _offset, _buffer, _bytes ])); };
function ima_memory_size(_memory) { return(__ima_call("ima_memory_size", [ _memory ])); };

function ima_audio_buffer_config_init(_format, _channels, _sizeInFrames, _data) {
	var _config = (__ima_call("ma_audio_buffer_config_init", [ _format, _channels, _sizeInFrames, undefined ]));
	(_config.pData) = _data;
	return(_config);
};

function ima_spinlock_create() { return(__ima_call("ima_spinlock_create", [])); };

function ima_android_recording_permission() { return(__ima_call("ima_android_recording_permission", [])); };
function ima_android_request_recording_permission() { return(__ima_call("ima_android_request_recording_permission", [])); };

function ima_uint64(_high, _low) { return({ __imaUint64: [ _high, _low ] }); };
