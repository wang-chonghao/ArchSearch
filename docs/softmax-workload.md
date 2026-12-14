# Softmax tile 示例与计算单元独占约束

运行：`python -B workloads/softmax.py`。输出到 `outputs/softmax/`，包含 1/2/4 CU、静态/动态调度的 JSON 和可独立分享的 HTML 流水图。

每个 Task 处理完整一行（默认 256 个 FP32，4 行）：load → max → sub → exp → sum → div → store。不同阶段使用独立 stream，依赖由读取/写入区域自动推导。max/sum 分别计 N-1 次比较/加法，sub/exp/div 各计 N 次 element_op。单元素 maximum/total 作为标量输入明确列入依赖；这不是 DSL 的隐式广播操作。该负载只描述耗时和数据依赖，不计算张量数值；不支持把一行拆到多个 CU 后再跨核规约。

架构为合成示例，非 PPU 校准参数。每 CU 有 VALU、SFU、Reduce 三个独立 Compute 实例；VALU 的 sub/div 共用一个资源，Reduce 的 max/sum 共用一个资源。真实架构若共用执行硬件，应把角色绑定到同一 Compute 实例，并为该实例声明所需能力，不能仅为不同指令类型虚构独立执行资源。

一个 Compute 实例同一时刻仅执行一个完整计算节点。服务时间仍为工作量/对应吞吐率；完成后才能执行后续节点，不允许以共享吞吐率形式重叠两个计算节点。不同实例可以并行。这里的节点是 tile 计算任务，并不模拟实际指令逐条发射。

默认一行每个计算阶段 1 us，load/store 各 1 us：1 CU 四行 28 us；2 CU 共享带宽，每波 2+5+2=9 us，共18 us；4 CU 一波4+5+4=13 us。单行 SFU 翻倍得到6.5 us；带宽减半得到9 us。这些是预先可解析的功能验证值。

`tests/unit/test_softmax.py` 同时验证不配置共享策略和配置共享带宽策略的场景：不同 stream、不同 matmul 指令绑定同一 cube 时，总时间为两项服务时间之和；绑定不同 cube 时可并行，并逐一检查计算资源占用区间不重叠。当前统一事件引擎保持该互斥约束。
