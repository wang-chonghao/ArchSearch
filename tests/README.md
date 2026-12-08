# 验证

运行 `python -B -m unittest discover -s tests -t . -v`，不需要 SDK、PPU 或第三方测试依赖。

- unit/：组件属性、策略、执行流、异步依赖、资源/容量与路由映射校验。
- st/：三份 JSON 输入到绑定计划的 CLI 流程，以及错误处理和输入保护。

这是基础框架的正确性测试，不是仿真器精度或性能测试。
