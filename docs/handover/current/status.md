# 当前状态

更新时间：2026-11-26（Asia/Shanghai）。

## 已实现

- 根 Git main 已初始化，骨架基线 `64da094`；实现尚在本地工作区收尾，未发布远程。
- 所有 gm-cli 和资源 MCP 通过 `tools/gm.py`，每次读取当前 Windows 系统静态代理，无代理时失败。
- miniaudio 0.11.26 + 同 tag Vorbis 固定入库，SHA256 锁定；931 条公开声明对应 656 条生成适配及 275 条专用适配，0 条待适配。这里是入口覆盖，不是逐函数运行验收。
- 受管类型/代际句柄、依赖、借用、对齐原生内存、PCM/事件队列、provider ABI、wire 异常封装、公开 GML 门面已接通。
- context/设备与录音双工队列、数据源、编解码、VFS、engine/sound/group/资源管理、DSP/重采样/格式声道转换、node graph、工具/预分配/同步对象都有适配路径。
- Android 暂停、焦点丢失、duck 直接进入原生控制，保存运行意图；录音权限 Java/GML 入口已接线。
- 生成、依赖锁校验、宿主测试、Windows/Android 构建、暂存 Runner 工程、文件包与 API/交接文档脚本已加入。

## 验证矩阵

| 项目 | 当前证据 |
|---|---|
| Python | 6 tests，代理与公开声明边界均通过 |
| 生成稳定性 | 适配/门面重复生成无变化，固定依赖哈希通过 |
| 原生宿主 Debug | 5/5 suites：foundation 37、runtime 40、advanced 35、codecs 19221、review 27 checks，全部 failures=0 |
| 编解码 | 合成 440 Hz 单声道 48 kHz，WAV/FLAC/MP3/Ogg Vorbis 均内存解码 4800 帧，能量及范围通过；WAV 编码往返另测 |
| PCM 并发 | 50000 帧 SPSC 顺序检查，事件 MPSC 40000 条计数检查通过 |
| Windows DLL Debug | 构建通过 |
| Windows VM / YYC | 暂存工程各 13 项检查，failures=0 且正常退出；新增 uint64 wire 检查待发布 DLL 回归 |
| 原生宿主 / Windows Release | 正在构建，结果待写入 |
| Android arm64 Release | NDK 30.0.15729638 / API 26，JNI 编译链接通过 |
| Android Java | android-35.jar + 真实 RunnerSocial/接口编译通过，Activity/生成 transport 使用 stub |
| Android APK / x86_64 模拟器 / ARM 真机 | 尚未运行；2026-11-26 adb devices 无连接设备 |
| 独立代码审查 | 网络恢复后审查完成；2 Critical + 3 Important 已在一次修复中补齐 RED→GREEN 回归，Debug 全套通过 |

## 重要边界

- `bindings/coverage.json` 是适配清单，[覆盖表](../../generated/coverage.md) 的测试列只标静态引用；没有测试引用的适配保持未单独验证。
- extgen buffer[] 缺少 GMBuffer vector decoder，已改为单 buffer 分段传输，生成文件不手改。多 buffer 用受检原生 memmove，不依赖 buffer_copy used_size。
- CRT abort 根因和修复见 [运行记录](../records/2026-11-26-runtime.md)。测试入口已捕获异常、关闭错误弹窗、设置超时；构建失败不运行旧二进制。
- allocator 门面参数使用默认分配器；自定义配置回调、VFS、同步 DSP 等需要编译原生 provider，不支持同步 GML 回调。
- 正式 project/extensions/IMiniAudio/IMiniAudio.yy 仍无函数声明：ResourceTool 2026.0.22 MCP 无法创建/导入 extensionfunction 列表。完整声明和产物在生成暂存工程；正式 .yy/.yyp 继续仅经 MCP 修改。

## 剩余收尾

- 完成审查修复后的发布重建及 uint64 wire 的 VM/YYC 回归，文件包核对。
- 保存本地提交，干净检出重建，记录精确结果。
- 正式扩展声明接入需要支持该操作的 MCP，或用户明确允许生成器写入该单个声明文件。
- 设备权限、焦点与暂停恢复、实际输出/录音、Android APK 安装需设备证据；不据交叉编译推断通过。
