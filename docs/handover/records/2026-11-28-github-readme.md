# 2026-11-28 英文 README 与仓库完善

用户明确“简介”指 README。本轮将主 README 改为英文，原中文说明保留为 README.zh-CN.md；仓库 About 继续使用用户先前指定的 `[Vibe Coding] Using by my own purpose.`。

## 内容与配置

- 首页新增 Windows 构建起步、试听项目说明、最小调用、公共 API 规则和文档导航。
- 明确 ExtensionCore 扩展及两个 Script 资源为必需依赖，当前 ZIP 未包含这些资源，不能直接当作完整独立导入包。
- 明确当前 shared dynamic transport 的封送/分发开销，未宣称为逐函数直接绑定。
- 保留 931 条入口适配与实际运行证据的区别；Android 继续只记录编译证据。
- 新增英文 CONTRIBUTING、Bug/Feature Issue 表单和 PR 模板；添加 gamemaker、gml、miniaudio、audio、gamemaker-extension、cpp、windows、android、dsp、native-extension 主题标签。
- 新增 `.github/workflows/checks.yml`，在 push main、pull_request 和手动触发时，用 Windows runner / Python 3.14 运行 `tools/verify.py --check-generated` 和 tracked output 检查。

CI 使用官方发布标签解析出的精确提交：checkout v7.0.1 为 `3d3c42e5aac5ba805825da76410c181273ba90b1`，setup-python v7.1.0 为 `6d4fd22b20465ccc0f7354476588e8df7c9ca0e0`。权限为 contents:read，不调用 gm-cli、extgen、宿主音频套件或设备测试。首次在线结果以 GitHub Actions 对应提交的运行记录为准。

## 本地验证

27 条原有/新增 Markdown 相对链接存在性、4 个 YAML 文件语法与必要字段检查通过；固定依赖 SHA256、931 条声明、6 项 Python 测试、生成稳定性通过。最终补充的交接链接也纳入推送前检查。此次未修改原生、GML 实现或正式 .yy/.yyp。

验证日志：`.artifacts/github-readme-20261128/verify.log`，SHA256 `6b448b2f7ada82bcd40184daad05c1d8795a2cfe2763a31cdf39ae5b549e7730`。GitHub API 已回读确认主题标签与 PUBLIC 可见性，网络操作经过 Windows 当前系统代理。
