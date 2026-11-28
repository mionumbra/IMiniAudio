# 当前状态

更新时间：2026-11-28（Asia/Shanghai）。

## 已实现

- 根 Git main 已发布至 GitHub 公开仓库 [mionumbra/IMiniAudio](https://github.com/mionumbra/IMiniAudio)，origin/main 已建立跟踪。骨架基线 `64da094`、实现 `12756d1`、生成稳定性 `14bcfbd`、换行策略 `8d0fede`、正式接入 `9669a02` 及试听工程 `34db9b9` 均包含在推送历史中。
- 所有 gm-cli 和资源 MCP 通过 `tools/gm.py`，每次读取当前 Windows 系统静态代理，无代理时失败。
- miniaudio 0.11.26 + 同 tag Vorbis 固定入库，SHA256 锁定；931 条公开声明对应 656 条生成适配及 275 条专用适配，0 条待适配。这里是入口覆盖，不是逐函数运行验收。
- 受管类型/代际句柄、依赖、借用、对齐原生内存、PCM/事件队列、provider ABI、wire 异常封装、公开 GML 门面已接通。
- context/设备与录音双工队列、数据源、编解码、VFS、engine/sound/group/资源管理、DSP/重采样/格式声道转换、node graph、工具/预分配/同步对象都有适配路径。
- Android 暂停、焦点丢失、duck 直接进入原生控制，保存运行意图；录音权限 Java/GML 入口已接线。
- 生成、依赖锁校验、宿主测试、Windows/Android 构建、正式产物同步、暂存 Runner 工程、文件包与 API/交接文档脚本已加入。

## 验证矩阵

| 项目 | 当前证据 |
|---|---|
| Python | 6 tests，代理与公开声明边界均通过 |
| 生成稳定性 | 适配/门面重复生成无变化，固定依赖哈希通过 |
| 原生宿主 Debug | 5/5 suites：foundation 37、runtime 40、advanced 35、codecs 19221、review 27 checks，全部 failures=0 |
| 编解码 | 合成 440 Hz 单声道 48 kHz，WAV/FLAC/MP3/Ogg Vorbis 均内存解码 4800 帧，能量及范围通过；WAV 编码往返另测 |
| PCM 并发 | 50000 帧 SPSC 顺序检查，事件 MPSC 40000 条计数检查通过 |
| Windows DLL Debug | 构建通过 |
| 暂存工程 Windows VM / YYC | 最终 Release DLL，各 14 项检查，failures=0 且 Igor complete / Game exited |
| 正式工程 Windows VM / YYC 编译 | 两者退出码 0 且 Igor complete；正式扩展与上述运行测试的暂存扩展逐文件一致 |
| 原生宿主 Release / Windows Release DLL | 5/5 suites，19360 checks、failures=0；发布 DLL 构建通过 |
| Android arm64 Release | NDK r30-beta2 / API 26，修复后 JNI 编译链接通过 |
| Android Java | android-35.jar + 真实 RunnerSocial/接口编译通过，Activity/生成 transport 使用 stub |
| Android APK / x86_64 模拟器 / ARM 真机 | 尚未运行；2026-11-26 adb devices 无连接设备 |
| 独立代码审查 | 网络恢复后审查完成；2 Critical + 3 Important 已在一次修复中补齐 RED→GREEN 回归，Debug 全套通过 |

## 重要边界

- `bindings/coverage.json` 是适配清单，[覆盖表](../../generated/coverage.md) 的测试列只标静态引用；没有测试引用的适配保持未单独验证。
- extgen buffer[] 缺少 GMBuffer vector decoder，已改为单 buffer 分段传输，生成文件不手改。多 buffer 用受检原生 memmove，不依赖 buffer_copy used_size。
- CRT abort 根因和修复见 [运行记录](../records/2026-11-26-runtime.md)。测试入口已捕获异常、关闭错误弹窗、设置超时；构建失败不运行旧二进制。
- allocator 门面参数使用默认分配器；自定义配置回调、VFS、同步 DSP 等需要编译原生 provider，不支持同步 GML 回调。
- ResourceTool 2026.0.22 MCP 无法创建/导入 extensionfunction 列表。用户于 2026-11-26 明确许可本次单文件例外，审阅过的生成声明已写入正式 IMiniAudio.yy；其余正式 .yy/.yyp 继续仅经 MCP 修改。

## 收尾与下一步

- 干净提取 `14bcfbd`：依赖/Python/生成稳定性和宿主 5/5 suites 通过；`8d0fede` 在 autocrlf=true/eol=crlf 的新克隆中仍通过生成校验。
- 阶段 0–6 已完成；发布文件包、逐文件 SHA256 与完整交接已准备，详见 [验证记录](../records/2026-11-26-validation.md)。
- 正式声明、Release DLL、Android Java/so 已接入；可重复同步用 `python tools/sync_project.py --config Release`，详见 [接入记录](../records/2026-11-26-integration.md)。
- 设备权限、焦点与暂停恢复、实际输出/录音、Android APK 安装需设备证据；不据交叉编译推断通过。

正式工程为 `project/project.yyp`；独立回归工程为 `.artifacts/runner-project/project.yyp`，可用 stage.py 重建。原审阅补丁、声明备份与接入摘要保留在 `.artifacts/integration/`。正式声明 SHA256 与编译日志哈希已写入接入收据；DLL/so 被 Git 忽略，干净检出后需构建并同步。

## GitHub 发布

2026-11-28 已将完整源码、GameMaker 工程、固定依赖、测试、示例与交接文档推送到上述公开仓库；新增试听对象和用户现有工程设置一并保存。当前工程 VM 编译、6 项 Python 测试、固定依赖与生成稳定性再次通过。详细记录见 [GitHub 发布记录](../records/2026-11-28-github.md)。构建产物、二进制与 .artifacts 按既有规则忽略；干净检出后按 README 构建并同步。

用户随后明确要求 Public，并从 mionumbra/ISDLMixer 逐字复制仓库简介。GitHub 已回读确认 PUBLIC，简介为 `[Vibe Coding] Using by my own purpose.`。

## 仓库首页与协作

2026-11-28 用户澄清“简介”指 README：主 README 已改为英文，原中文说明保留为 README.zh-CN.md。补齐了构建起步、6 项资源依赖、最小调用、动态传输开销及平台证据边界；新增 CONTRIBUTING、Issue/PR 模板、10 个仓库主题标签和 Windows 基础 CI。CI 只检查依赖、声明、Python 测试和生成稳定性，不作为原生/Runner/设备证据。详见 [仓库完善记录](../records/2026-11-28-github-readme.md)。

已明确当前 ZIP 不包含 ExtensionCore，迁入其他工程时须另带该扩展及两个脚本；正式工程依赖完整。打包依赖补齐可作为后续构建工具改进，本轮未改变打包行为。
