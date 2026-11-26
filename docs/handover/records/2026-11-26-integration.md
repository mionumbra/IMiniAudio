# 2026-11-26 正式工程接入

用户回复“允许。”后，将已审阅的生成声明写入正式 `project/extensions/IMiniAudio/IMiniAudio.yy`，并同步 Windows Release DLL、Android Java 源及 arm64-v8a so。该单文件元数据例外已获明确授权；未来正式 .yy/.yyp 仍遵循 ResourceTool MCP 约定。

## 声明与产物

应用前确认 `.artifacts/integration/IMiniAudio-extension.patch` 仍精确对应当前正式声明到暂存声明的差异。旧声明备份至 `.artifacts/integration/before/IMiniAudio.yy`，随后逐字节复制生成声明，包含 4 个 transport 函数、Windows proxy、Android 类及 RECORD_AUDIO 权限。

- 原声明 SHA256：`3c05b8329155c678c7836a5e97241cd2fcc6728f202eb91130d38d9f3db1744b`。
- 新声明 SHA256：`b83c0d395d68b7a7b000fa77cb39bbae47f1b80e4b476edc1acc69c0a2ce0f59`。
- 新增 `tools/sync_project.py`，同步原生库、生成 Android glue 与手写 Java，逐文件核对 SHA256，不修改 .yy/.yyp。
- 正式扩展与此前通过 VM/YYC 各 14 项运行检查的暂存扩展逐文件一致。

生成 glue 从 extgen 暂存产物复制，不手工修补。DLL/so 被 Git 忽略；干净检出后构建，再运行 `python tools/sync_project.py --config Release`。也可用 `--platform windows` 或 `--platform android` 同步单个平台。

## 正式工程编译

所有 gm-cli 均由 `python tools/gm.py` 读取 Windows 当前系统代理。正式 `project/project.yyp` 的 Windows VM 和 YYC 编译均退出码 0，日志含 `Igor complete.`；YYC 显示 0 个警告、0 个错误。机器相关 VS 路径通过临时 toolchain options 传递，未写入正式 gm-options.json。

日志为 `.artifacts/formal-vm-compile.log` 与 `.artifacts/formal-yyc-compile.log`。完整命令、文件及日志 SHA256 见 [同名 JSON](2026-11-26-integration.json)。正式工程本次仅编译；运行结果沿用内容相同的暂存 smoke 证据，见 [验证收据](2026-11-26-validation.md)。

Android 完整 APK、x86_64 模拟器、ARM 真机、实际输出/录音和焦点/暂停行为仍需设备验证，本次接入未新增这些证据。

Ruling: 正式扩展资源按原始字节入库，避免 Git 换行转换改变审阅声明及收据哈希。误判成本：该目录的文本换行需由来源工具负责。
