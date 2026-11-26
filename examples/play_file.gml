/// @desc          创建文件播放所需的受管资源；调用方在结束时释放 sound，再释放 engine。
/// @arg    {String} path 可由原生文件系统访问的绝对路径。
function iminAudioExamplePlayFile(_path) {
	var _config = (ima_engine_config_init());
	var _init = (ima_engine_init(_config));
	if ((_init.result) != IMA_SUCCESS) then throw("Engine init failed: " + (string(_init.result)));
	var _engine = (_init.engine);
	var _soundInit = (ima_sound_init_from_file(_engine, _path, 0, undefined, undefined));
	if ((_soundInit.result) != IMA_SUCCESS) {
		ima_engine_uninit(_engine);
		throw("Sound init failed: " + (string(_soundInit.result)));
	};
	var _sound = (_soundInit.sound);
	ima_sound_set_end_callback(_sound, 1);
	ima_sound_start(_sound);
	return({ engine: _engine, sound: _sound });
};
