# IMiniAudio 交接入口

阅读顺序：本页 → [当前状态](docs/handover/current/status.md) → 对应专题 → 必要历史记录。

目标：miniaudio 公共 API 全量覆盖，C API 对照优先，Windows x64 / Android arm64 优先。

- [架构与接口契约](docs/handover/current/architecture.md)：句柄、所有权、结果、实时线程及 provider。
- [绑定与生成](docs/handover/current/bindings.md)：覆盖口径、生成流程、文件归属、资源 MCP。
- [平台与验证](docs/handover/current/platforms.md)：系统代理、工具链、构建和设备证据。
- [执行计划](docs/superpowers/plans/2026-11-26-iminiaudio.md)：阶段清单。
- [历史记录](docs/handover/records/)：按日期追加；当前约定以 current/ 与源码为准。

所有 gm-cli 调用必须使用当前 Windows 系统代理：统一入口 `python tools/gm.py`。
