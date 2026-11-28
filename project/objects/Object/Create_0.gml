_imaEngine = 0;
_imaSound = 0;

var _config = (ima_engine_config_init());
var _engineInit = (ima_engine_init(_config));

if ((_engineInit.result) != IMA_SUCCESS) then throw("Engine init failed: " + (ima_result_description(_engineInit.result)));

_imaEngine = (_engineInit.engine);

var _flags = (IMA_SOUND_FLAG_STREAM | IMA_SOUND_FLAG_NO_SPATIALIZATION);
var _soundInit = (ima_sound_init_from_file(
	_imaEngine, (get_open_filename("", "")),
	_flags, undefined, undefined
));

if ((_soundInit.result) != IMA_SUCCESS) {
	ima_engine_uninit(_imaEngine);
	_imaEngine = 0;
	throw("Sound init failed: " + (ima_result_description(_soundInit.result)));
};

_imaSound = (_soundInit.sound);

ima_sound_set_looping(_imaSound, true);
ima_sound_set_volume(_imaSound, 0.7);

var _result = (ima_sound_start(_imaSound));
if (_result != IMA_SUCCESS) then show_debug_message(ima_result_description(_result));