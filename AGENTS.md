# IMiniAudio 工作约定

- 首先阅读 HANDOVER.md → docs/handover/current/status.md → 相关专题，核对源码和证据。
- 所有 gm-cli（包括资源 MCP）必须经过 `python tools/gm.py`；从 Windows 当前系统代理读取，禁止无代理直接调用或固定历史端口。
- GML 遵循用户提供的码风：TAB、局部/参数 `_` 前缀、公共成员小驼峰、控制结构末尾分号等。用户新指令优先于 project/AGENTS.md 的旧示例。
- 正式项目 .yy/.yyp 仅通过 gamemaker-resource-tool MCP 修改；生成器在暂存区生成资源声明。生成文件不手工修补。
- 所有权、线程与返回形状变更先更新 architecture.md；每个能力阶段同步 status、专题、覆盖报告和 records。
- Windows 宿主、Windows VM、YYC、Android 编译、x86_64 模拟器、ARM 真机分别记录。缺少证据保持未验证。
- 保留用户已有工作；清理操作仅针对核对过绝对路径的本项目生成目录。
