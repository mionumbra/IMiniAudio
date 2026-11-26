# 2026-11-26 验证收据

对应运行源码提交 `14bcfbd`；完整实现为 `12756d1`，换行策略为 `8d0fede`。后续文档和打包修改不改变本次运行的原生/GML/测试代码。
机器可读的工具版本、结果及 SHA256 见 [同名 JSON](2026-11-26-validation.json)。原始日志保存在本工作区 `.artifacts/`，不随 Git 提交。

## 结果

| 检查 | 结果 |
|---|---|
| 固定依赖、公开声明、Python、生成稳定性 | SHA256 正确，931 条公开声明，6 tests，重复生成稳定 |
| 宿主 Debug / Release | 各 5/5 suites：37 + 40 + 35 + 19221 + 27 = 19360 checks，failures=0 |
| WAV/FLAC/MP3/Ogg Vorbis | 合成 440 Hz / mono / 48 kHz 输入，各解码 4800 帧；能量、振幅和调用方输入修改后的存活检查通过 |
| PCM / 事件队列 | SPSC 50000 帧顺序；MPSC 40000 条计数通过 |
| Windows DLL | 最终 Debug / Release 均构建通过；交付与 Runner 使用 Release |
| GameMaker VM / YYC | 各 14 checks，failures=0，Igor complete / Game exited |
| 正式工程 VM / YYC 编译 | 授权接入后均退出码 0 且 Igor complete，见接入收据；运行检查仍按上行暂存 smoke 记录 |
| Android arm64 JNI | NDK r30-beta2，API 26，编译链接通过 |
| Android Java | android-35 + 真实 RunnerSocial/接口编译通过，Activity/生成 transport 为 stub |
| 干净源码 | Git archive 14bcfbd：依赖/Python/生成稳定性与全套宿主 Debug 通过 |
| Windows CRLF 克隆 | checkout 8d0fede，autocrlf=true / eol=crlf，依赖哈希与生成稳定性仍通过 |
| 独立审查 | 2 Critical + 3 Important；新增 6 个失败子用例，修复后 review 27 checks 和全套 Debug/Release 通过 |

## 复现命令

```powershell
python tools/verify.py --check-generated
python tools/test_native.py --config Debug
python tools/test_native.py --config Release
python tools/build.py --target windows --config Release
python tools/build.py --target android --config Release
python tools/test_android_java.py
python tools/sync_project.py --config Release
python tools/gm.py compile project/project.yyp --target windows --runtime vm
python tools/stage.py --config Release --smoke
python tools/gm.py run .artifacts/runner-project/project.yyp --target windows --runtime vm
python tools/gm.py run .artifacts/runner-project/project.yyp --target windows --runtime native
python tools/package.py
```

YYC 使用暂存 gm-options.json 中的本机 VsDevCmd.bat。所有 CLI 和资源 MCP 都经 gm.py 读取当前系统代理。
日志中的明确测试标记与正常结束共同作为通过条件，退出码不能单独证明 Runner 检查通过。

## 交付与尚未验收

文件包 `.artifacts/dist/IMiniAudio-0.1.0.zip` 内含逐文件 `sha256.json`，包旁另有 `.zip.sha256`；它是资源文件包，尚非 `.yymps`。源码、生成器与交接文档已纳入本地 Git。

正式扩展声明已于 2026-11-26 按用户明确许可接入 `project/extensions/IMiniAudio/IMiniAudio.yy`，包含 4 个传输函数、Windows 代理、Android 类及录音权限。Windows Release DLL、Android Java/so 已同步，正式 VM/YYC 编译通过。审阅补丁、原文件备份及 preview.json 保留在 `.artifacts/integration/`；授权范围、逐文件哈希及编译证据见 [接入记录](2026-11-26-integration.md) 与同名 JSON。该接入不改变上述运行源码及测试结果。

931 是入口适配数，未单独验证的函数和条件路径保持未验证。Android 完整 APK、x86_64 模拟器、ARM 真机、实际设备录音/输出、焦点/暂停/销毁交叠，以及资源管理器待处理任务退出压力尚未专项验收。
