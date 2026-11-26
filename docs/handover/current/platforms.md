# 平台与验证

## 系统代理（用户明确要求）

所有 gm-cli 调用，包括 npx 启动及资源工具 MCP，必须走 Windows 当前系统代理。
统一使用 `python tools/gm.py`，每次读取 HKCU Internet Settings 并替换子进程 HTTP(S)/npm 代理环境。
禁止固定历史端口；代理缺失或配置不支持时失败，禁止退回直连。代理地址不作为仓库配置持久化。
2026-11-26 VM、YYC、MCP 暂存操作和 CLI 版本查询均经该入口。

## 本次工具链

- Windows x64，Visual Studio 18 2026，MSVC 19.51，Windows SDK 10.0.26100.0。
- CMake 4.4.3、Python 3.14.7、Node 24.21.0、gm-cli 2.4.1、extgen v1.d8c68bd。
- GameMaker Runner 2026.0.0.23；VM 与 YYC 分别编译运行。
- Android SDK、NDK r30-beta2（Pkg.Revision 30.0.15729638-beta2）、arm64-v8a、原生最低 API 26、C++ static STL。
- Java 检查用 javac 25.0.5、android-35.jar 和本地真实 RunnerSocial/接口；Activity 与生成 transport 用 stub。

## 已验证及限制

宿主 Debug/Release 各 5/5 suites、19360 checks，WAV/FLAC/MP3/Ogg Vorbis 内存解码、PCM/事件队列、空后端设备生命周期、DSP、VFS、借用/映射及 provider 代表性路径通过。

最终 Release DLL 在暂存 GameMaker 工程的 VM 和 YYC 各运行 14 项检查：结果标记 failures=0，并且 Igor complete / Game exited。代表性缓冲区、异常、枚举、设备分页及 uint64 传输通过，不据此推断 931 个入口均已逐项运行。

正式工程接入后，VM 与 YYC 又分别编译通过（退出码 0，Igor complete）；正式扩展目录和上述暂存扩展逐文件 SHA256 一致。本次正式工程检查为编译检查，运行回归证据来自暂存 smoke。

Android arm64 的 JNI 编译链接和 Java 检查通过；尚未编译完整 APK、安装运行或听音。2026-11-26 adb 无连接设备，x86_64 模拟器与 ARM 真机均无本次证据。录音权限、focus/duck、前后台、设备变化、销毁交叠和重复进入退出仍需实机/模拟器专项验证。

Windows 本机真实输出/录音设备的全面兼容、resource manager 队列中未完成任务的退出压力也未在本轮单独验收。空后端生命周期证据与实际硬件行为分别记录。

详细命令、源码提交、产物与日志哈希见 [验证记录](../records/2026-11-26-validation.md) 及同名 JSON 收据。
