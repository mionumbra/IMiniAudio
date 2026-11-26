# 示例

`play_file.gml` 是可加入 GameMaker Script Asset 的文件播放示例，需正式扩展声明或 `tools/stage.py` 生成的完整暂存扩展。示例函数返回 engine/sound，Step 中轮询 `ima_update()`，结束时先 `ima_sound_uninit(sound)`，再 `ima_engine_uninit(engine)`。文件路径由调用者提供；原生文件系统不使用 GameMaker 的虚拟文件句柄。

`tests/gml/Create_0.gml` 是自动退出的 Runner 回归，包含波形 PCM、越界/失效句柄、多 buffer 格式转换、同 buffer 切片、原生内存往返、设备分页。运行方法见根 README。

更完整的离线 engine、WAV 编解码、LPF、设备队列、VFS、映射、环形缓冲区、原生 provider 及生命周期示例可参考 `tests/native/runtime_tests.cpp`、`advanced_tests.cpp`。这些测试能说明接口用法，不能代替所有平台的听音与设备验证。
