# 绑定与生成

## 文件归属与顺序

- `api.gmidl` / `config.json`：extgen 的传输声明和配置。root/native 的 CMake、code_gen、内部 GML 由 extgen 产生；不手改生成产物。
- `native/src/iminiaudio/`：手写实现和 Python 生成的 adapters；`native/src/CMakeLists.txt` 是保留的构建定制。
- `gml/IMiniAudio.gml`：手写辅助门面，`tools/generate_gml.py` 附加所有公共绑定及枚举常量到正式 API Script 的 .gml。
- `third_party/`：固定源码，lock.json 锁 SHA256。普通构建无需联网下载。
- `bindings/upstream.json`：公开声明；types.json 为 Clang AST 类型；manual.json、*-facade.json 由适配生成脚本消费。
- 正式 .yy/.yyp 默认只经资源 MCP；本次 IMiniAudio.yy 的生成声明接入有用户明确授权的单文件例外，见接入记录。extgen 写 `.artifacts/resource-staging`；`tools/stage.py` 将完整资源组合到 `.artifacts/runner-project`。
- `tools/sync_project.py` 将构建 DLL/so、extgen Android glue 和手写 Java 源同步至正式扩展，逐文件校验 SHA256，不修改资源元数据。生成 glue 优先来自暂存区；干净检出可使用已提交的同版本 glue。

`python tools/generate_all.py` 按顺序生成声明清单、PCM、sample、channel、preallocated、control、通用适配、GML 门面，再运行 extgen。`--skip-extgen` 只重建适配；`tools/verify.py --check-generated` 验证固定依赖、6 项 Python 测试及适配重复生成稳定性。

类型元数据已入库。上游版本改变后，使用 Android NDK Clang 的 `-x c -Xclang -ast-dump=json -fsyntax-only` 对固定头文件生成 AST，再用 `tools/inspect_types.py` 更新类型。不要把实现段和内嵌 ma_dr_* 计入公开函数清单。

## 覆盖口径

当前931条声明有656条生成适配、275条专用适配。`docs/generated/public-api.md` 是签名；`tools/coverage.py` 生成适配和测试静态引用表。引用不代表测试已通过，宿主/VM/YYC/Android 编译/设备收据分别见 status。

大结果必须分页或明确容量管理；最大返回容量 1 MiB，默认共享返回区至少 64 KiB。设备枚举每方向最多16条。provider 类型和默认分配器差异见 docs/api-contract.md。

## 已确认工具差异

extgen v1.d8c68bd 的 buffer[] 缺少 vector<GMBuffer> decoder，GMIDL 改为一个 GMBuffer 和动态值 envelope；多缓冲区分段由手写门面处理。pointer 返回类型解析、enum Value 构造、配置工厂 pointer 字段保留都已有回归。

ResourceTool 2026.0.22 可以创建 Script/Object、事件和房间实例，但不能创建 extensionfunction，resource_set 不能把 JSON 字符串转换为扩展函数/文件 ResourceList。2026-11-26 用户明确允许本次审阅生成声明接入，正式声明现已导入并通过 VM/YYC 编译。该授权仅覆盖本次单文件接入；未来元数据修改继续遵循资源 MCP 约定。

## 换行与干净重建

Python 生成器显式输出 LF，`.gitattributes` 固定生成源、JSON、GML 和文档为 LF；上游源码按原始二进制字节保存，防止 Git 的 autocrlf 改变锁定哈希。普通生成及宿主构建不依赖未提交的工具缓存，首次干净提取的完整验证证据见 records。

正式扩展目录按原始字节保存，保留 extgen 及平台源的换行，避免 Git 转换改变已审阅声明与逐文件收据哈希。此处是复制的发布资源，换行由来源工具负责。
