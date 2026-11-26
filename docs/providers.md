# 编译原生 provider

provider 是编译进同一个 IMiniAudio 原生扩展的 C++17 实现。入口为 `native/src/iminiaudio/providers.hpp` 的 `NativeProviderV1`，当前 ABI 为 1；使用 `register_native_provider()` 登记，名称不可重复。每个 entry 保存完整 C++ 类型，解析时 `std::any_cast` 严格匹配。GML 仅传 `{provider: "name", entry: "entryName"}`。

```cpp
auto provider = std::make_shared<ima::NativeProviderV1>();
provider->name = "my.audio";
provider->entries["log"] = static_cast<ma_log_callback_proc>(&my_log_callback);
ima::register_native_provider(provider);
```

```gml
var _ref = { provider: "my.audio", entry: "log" };
var _callback = (ima_log_callback_init(_ref, undefined));
ima_log_register_callback(_log, _callback);
```

为 vtable 注册 `const ma_node_vtable*` 等精确类型；userdata 需要 `void*`，不要用实际 `MyState*` 类型登记。provider 自己持有 userdata、vtable、函数及动态 backend 的全部存储。注册表在库生命周期保留 provider，对象配置还会保留解析引用。不要把指向局部栈的指针放入 entry。

将 provider 的 .cpp 加到 `native/src/CMakeLists.txt`，初始化代码必须在第一次 GML 使用前执行。宿主测试构建使用独立 CMake，若要宿主测试 provider，同步添加对应源码。不要修改 code_gen。代码必须针对目标 ABI 单独构建；Windows 指针和 arm64 指针不可混用。

在音频线程运行的 callback 禁止调用 GML、分配内存、等待锁、进行文件/网络操作或抛出异常。使用预分配 PCM/事件队列沟通。VFS、解码器与 allocator 的线程/重入契约遵循 miniaudio，provider 自行保证。provider 控制入口同样不得让 C++ 异常越过上游 C 回调边界。

`NativeVaListProviderV1` 的签名为 `std::function<ma_result(const std::function<ma_result(va_list)>&)>`。provider 在真实 C 可变参数调用帧内同步调用 consumer，不能保存或异步转发 va_list。宿主 advanced_tests.cpp 提供可运行示例。
