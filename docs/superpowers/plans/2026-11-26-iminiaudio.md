# IMiniAudio Implementation Plan

执行方式：当前工作区内顺序实施，用户已要求 Implement the plan。

Goal：实现 miniaudio 全量公共 API 的 GameMaker 绑定及交接体系。
Architecture：公共 GML / extgen 传输 / C++17 适配 / 固定 miniaudio；受管句柄与队列承接线程差异。
Spec：../specs/2026-11-26-iminiaudio.md。

- [x] 0. 根目录 Git 基线、系统代理入口、依赖锁、生成构建、API 清单、交接文档。
- [x] 1. ABI、句柄、buffer、内存、事件、PCM 队列、provider、能力查询与退出。
- [x] 2. context、设备、录音/双工、数据源、编解码、VFS、Vorbis。
- [x] 3. engine、sound/group、资源管理、流式播放、调度、淡变、空间音频。
- [x] 4. 格式/声道转换、重采样、滤波、增益、延迟、波形/噪声、节点图、自定义处理。
- [x] 5. 公开工具与条件接口收口、Android JNI/打包/权限/焦点/生命周期。
- [x] 6. 完整回归、示例、文档、打包、干净检出复现。

每阶段：先建立有意义的失败测试，再实现并运行对应检查；阶段成果同步 status、专题、覆盖与 records。
Review Focus：失效/借用句柄；缓冲区大小与乘法溢出；异步释放；音频线程分配/阻塞；Android 暂停恢复。

Ruling: 在用户指定的新仓库原位建立基线并实施，避免另建工作树使共享工作区仍停留在骨架；现有基线保留于 Git。
Ruling: 正式项目元数据只经资源 MCP；extgen 在暂存区产生声明。

2026-11-26 进展：阶段 0–5 已完成适配和代表性宿主检查。阶段 6 正在完成发布复测、干净检出与交付包；正式扩展声明导入保持待决。Android 编译和 Java 检查已通过，设备行为仍未验证。
Ruling: 入口覆盖与运行证据分别报告，不将 931 条入口清单等同于逐函数验收。误判成本：仍需为未单测的条件路径补充专项证据。

2026-11-26 收尾：Debug/Release、发布 DLL、VM/YYC、Android 编译/Java、干净源码构建及 CRLF 克隆校验均已通过。用户随后明确许可本次单文件生成声明接入；正式声明及平台产物已同步，正式工程 VM/YYC 编译通过。阶段 6 的回归、示例、文档、文件包和正式接入已完成，设备专项验证仍按边界单列。见 docs/handover/records/2026-11-26-integration.md。
