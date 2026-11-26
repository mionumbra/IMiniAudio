# 公共接口契约

固定上游为 miniaudio 0.11.26。公开函数 `ma_xxx` 对应 `ima_xxx`，枚举 `ma_format_f32` 对应 `IMA_FORMAT.F32`；匿名常量及可直接提取的数值宏使用 `IMA_` 前缀。逐函数签名见 [public-api.md](generated/public-api.md)，适配统计及测试引用见 [coverage.md](generated/coverage.md)。

## 调用与返回

无输出的 `ma_result` 函数直接返回结果码；带输出参数时返回 struct，例如 `ima_waveform_init(config)` 返回 `{result, waveform}`，读取 PCM 返回 `{result, framesRead}`。纯查询直接返回值；多个查询输出返回具名 struct。配置构造器返回可修改的 struct，缺省字段沿用上游默认值。函数末尾的 allocator 参数在 GML 门面中省略并使用默认分配器；配置中的 allocationCallbacks 支持原生 provider。

上游失败保留 `ma_result`。句柄类型错误、失效句柄、容量、数值或 provider 误用抛出 `{name: "IMiniAudioBindingError", message, api}`。检查 result 后再使用输出句柄，失败初始化返回 0。空的可选句柄使用 `undefined` 或 0。

GML 的 int64 有符号。`ima_uint64(high32, low32)` 可传递全部无符号 64 位位型；大于 INT64_MAX 的原生无符号返回值使用相同 `{__imaUint64: [high32, low32]}` 结构。不要对该结构进行 GML 数值运算。

## Buffer 与内存

`ima_buffer(gmlBuffer, byteOffset = 0)` 创建同步调用切片。帧数、采样数、字节数按各函数签名区分，偏移必须满足格式对齐及容量要求。同步 PCM 直接访问 buffer；跨调用保留的解码输入、音频缓冲区数据、资源管理器注册数据会复制到原生内存。注册数据注销后保守保留至 manager 释放。

`ima_memory_alloc(bytes)` / `ima_memory_read` / `ima_memory_write` 管理独立原生内存，`ima_memory_free` 释放。预分配 API 需要此类内存句柄，并校验尺寸和对齐；对象释放前内存被依赖关系固定。

`*_acquire_read/write`、`*_map` 返回有范围的内存租约。读租约不可写；必须通过相应 commit/unmap 关闭，不能通过 `ima_handle_free` 释放，不能由租约再派生内存视图。映射期间禁止移动或销毁父缓冲区。关闭后视图句柄失效。

## 句柄与依赖

句柄包含代次及类型。父资源被拥有资源使用时禁止释放；先释放 sound 再释放 engine，先释放打开的 VFS file 再释放 VFS。上游返回的内部对象通常是借用视图：父对象销毁会使它失效，`ima_handle_release_view` 仅释放此类视图登记，不销毁原生父对象。`ima_handle_free` 用于独立的受管拥有对象；优先使用对应 `ima_*_uninit` 保持清晰。

节点图连接、数据源链及预分配内存建立依赖。不要建立资源依赖环；适配层会拒绝检测到的环。结束时调用 `ima_shutdown()`，停止设备、按依赖顺序释放资源并清空事件。

## 回调与事件

设备队列方式：创建 `ima_pcm_queue_create(format, channels, capacityInFrames)`，在 `ima_device_init(context, config, playbackQueue, captureQueue)` 传入方向队列；无此方向时传 undefined。播放欠载补静音，录音溢出报告统计。`ima_pcm_queue_stats` 查询实际读写、欠载及丢弃计数。

`ima_update(limit = 256)` 返回 `{events, dropped}`，GML 主线程轮询。kind 1 为声音结束（含 object、token），2 为设备通知，3 为生命周期启动失败（token 携带结果码位型）。首次 `ima_sound_set_end_callback(sound, token)` 必须在声音启动前调用；之后可原子替换 token。音频线程不调用 GML。

同步回调（自定义 node/data source、VFS、allocator、解码/重采样 backend、任务）需要编译进扩展的 provider。见 [providers.md](providers.md)。`ima_log_postf(log, level, format, argumentsArray)` 将可支持的标量 printf 参数数组格式化；`postv` 接收提供真实 va_list 的原生 provider。拒绝 `%n`、动态星号宽度及不支持的格式。

## 设备与 Android

`ima_context_get_devices(context, offset = 0, limit = 16)` 同时返回 playback/capture 当前页、playbackTotal/captureTotal。每个 id 是独立复制的受管句柄，使用后通过 `ima_handle_free` 释放，否则会固定 context。每页最多 16 个设备。

Android 至少 API 26。`ima_android_recording_permission()` 返回 1 已授权、0 未授权、-1 无 Activity/非 Android；`ima_android_request_recording_permission()` 返回 1 已授权、2 请求已排入 UI 线程、-1 不可用，之后轮询权限状态再创建录音设备。Java 包含 RECORD_AUDIO manifest 权限，未授权时不要启动录音。

Java 生命周期直接进入原生控制：暂停或焦点丢失停止设备，恢复时只启动调用者仍请求运行的设备；duck 使用设备 master gain 的 0.2 倍，恢复原增益。它不依赖 GML Step 事件。Android 实机、系统权限对话框与前后台恢复的验证证据独立记录。

## 审查确认的生命周期限制

`ima_audio_buffer_ref_set_data` 会复制新的 PCM，但只允许在没有受管拥有者依赖该数据源时替换。必须先释放使用该源的 sound 等消费者；仅调用 stop 不足以证明实时读者已退出。缓冲区存在活动 map 租约时同样不能替换。

getter 的借用句柄跟随实际注册的原生所有者。断开 next/current 链接后，经 getter 得到的别名仍能固定实际数据源；释放最后一个消费者后，实际所有者可以释放，其别名随之失效。

`ima_audio_buffer_unmap` / `ima_audio_buffer_ref_unmap` 返回 `MA_AT_END` 时，租约和 memory 句柄同样已经关闭，可以 seek、重新 map 或释放父资源。不要再次 unmap 同一租约。

配置工厂会在嵌套字段中保留精确类型的已注册 provider 描述，例如 engine 的 `pitchResampling` 经 node/sound 配置工厂复制的 vtable 与 userdata。provider 的状态和线程契约仍由原生实现负责。
