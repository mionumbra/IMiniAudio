# IMiniAudio 设计规格

用户已确认：公共 API 全覆盖；C API 对照；Windows x64 / Android arm64 优先；Vorbis；GML PCM 队列加原生 provider；保留 ma_result 及具名输出结构。

范围：miniaudio 0.11.26 的公开函数、配置、枚举、常量与回调能力。内嵌第三方内部符号不计公共覆盖。provider 类型、平台差异和验证状态显式标注。

接口、生命周期和线程契约见 docs/handover/current/architecture.md；交接入口 HANDOVER.md。

完成标准：所有公共声明归类；首轮纳入项实现并关联测试；Windows/Android 各类证据分开记录；可重复生成、干净构建、可分发扩展及完整文档。

2026-11-26 追加约束：所有 gm-cli，包括资源 MCP，必须使用 Windows 当前系统代理。
