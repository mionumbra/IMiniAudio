# IMiniAudio

[English](README.md) | 简体中文

为 GameMaker 提供 miniaudio 公共 API 的原生绑定。固定 miniaudio **0.11.26**，包含同版本 Vorbis，目标为 Windows x64 与 Android arm64。931 个公开函数已有适配入口；验证仍按宿主、VM、YYC、Android 编译和设备分别记录，见 [HANDOVER.md](HANDOVER.md)。

公共名称为 `ima_*`。原生对象使用带类型、代次及依赖校验的句柄，PCM 通过 GameMaker buffer 传输；同步自定义处理需要编译进扩展的原生 provider。请先读 [接口契约](docs/api-contract.md)、[API 签名](docs/generated/public-api.md) 和 [覆盖表](docs/generated/coverage.md)。

## 开发与验证

需要 Windows、Python 3、CMake、C++17、extgen 和 GameMaker gm-cli。当前验证工具链为 VS 2026 / MSVC 19.51、extgen v1.d8c68bd、gm-cli 2.4.1、Runner 2026.0.0.23。Android 使用 NDK r30-beta2（30.0.15729638），最低 API 26。依赖源码已经入库，普通生成/构建不需要再次下载。类型 AST 元数据见 bindings/types.json。

```powershell
python tools/verify.py --check-generated
python tools/generate_all.py --extgen D:/GM-ExtensionGenerator/extgen.exe
python tools/test_native.py --config Debug
python tools/test_native.py --config Release
python tools/build.py --target windows --config Release
python tools/build.py --target android --config Release
python tools/test_android_java.py
python tools/sync_project.py --config Release
```

SDK、NDK、Java、Ninja 与 VS 路径见各脚本参数及暂存工程配置；宿主测试当前固定使用 VS 2026。构建输出为 `.artifacts/bin/<platform>/<configuration>`。`sync_project.py` 将构建库与 Android Java 源同步至正式扩展目录，并逐文件校验 SHA256；可用 `--platform windows` 或 `--platform android` 单独同步。DLL/so 不入库，干净检出后须先构建并同步；同步脚本不修改 .yy/.yyp。`tools/vendor.py` 仅在需要重新下载锁定依赖时使用；提交前用 verify 检查 SHA256。

所有 gm-cli 命令必须使用 `python tools/gm.py`，包括 ResourceTool MCP。启动器每次读取 Windows 当前系统静态 HTTP(S) 代理，并设置 Node 网络环境；代理缺失或配置不支持时明确失败，不会退回直连。`.mcp.json` 已指向此启动器。

## 正式工程与 Runner 回归

正式 `project/project.yyp` 已接入扩展声明、Windows DLL 与 Android 资源，并通过 Windows VM/YYC 编译。2026-11-26 用户明确许可将审阅过的生成声明写入单个 `IMiniAudio.yy`，解决当前 ResourceTool 无法创建 extensionfunction 的接入阻碍；详见 [接入记录](docs/handover/records/2026-11-26-integration.md)。其余正式 .yy/.yyp 仍遵循 [project/AGENTS.md](project/AGENTS.md)，通过 gamemaker-resource-tool MCP 修改。

`stage.py` 将 extgen 声明、Java/JNI 资源和构建产物组合成独立生成工程，位于 `.artifacts/runner-project`，供回归及审阅。正式扩展目录与本次通过回归的暂存扩展逐文件一致。

```powershell
python tools/stage.py --config Release --smoke
python tools/gm.py run .artifacts/runner-project/project.yyp --target windows --runtime vm
python tools/gm.py run .artifacts/runner-project/project.yyp --target windows --runtime native
```

YYC 需在暂存工程 `gm-options.json` 配置 `gms2.windows.visualStudioSdk` 为本机 VsDevCmd.bat，或通过 gm-cli toolchain options 传入。脚本新增 smoke object/事件/room instance 也使用资源 MCP。通过标准为 `IMINIAUDIO_GML_RESULT checks=14 failures=0` **及正常退出**，不能仅依据进程退出码。

Android Java/JNI 打包资源已同步至正式扩展 AndroidSource，声明含 RECORD_AUDIO 权限。Java 编译检查只验证生命周期代码及真实 Runner 接口；设备验证、完整 APK 安装和听音需要单独执行。Android 初始化、权限、焦点与资源释放说明见 [接口契约](docs/api-contract.md)。

## 交付文件包

```powershell
python tools/package.py
```

默认输出 `.artifacts/dist/IMiniAudio-0.1.0.zip`，包含暂存扩展、Windows DLL、Android arm64 so、两个 Script 资源、示例和完整交接文档。压缩包内 `sha256.json` 校验各文件，旁边的 `.zip.sha256` 校验压缩包本身。这是资源文件包，尚未生成 `.yymps`。当前打包脚本不包含 ExtensionCore；迁入其他项目时必须另带 ExtensionCore 扩展及其两个 Script 资源。正式工程包含完整依赖。

最新验证收据见 [2026-11-26 验证记录](docs/handover/records/2026-11-26-validation.md)。

## 目录与交接

- `gml/`：手写公共辅助门面；`project/scripts/IMiniAudio_API/`：生成的完整 API。
- `native/src/iminiaudio/`：原生注册表、队列、适配、provider 和生命周期；`native/code_gen/`：extgen 产物。
- `bindings/`：公开声明、类型、适配清单；`tools/`：代理、MCP、生成、构建、验证与暂存。
- `tests/`、`examples/`：宿主、Runner 回归及使用示例。
- `HANDOVER.md` → `docs/handover/current/status.md` → 当前专题 → 必要的 `records/`。

生成文件不手改。上游许可证保留于 third_party；本项目尚未单独选择发布许可证。
