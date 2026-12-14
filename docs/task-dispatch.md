# Task 到 CU 的静态绑定与动态派发

## 边界

负载 DSL 定义工作、数据访问和 Task 内的顺序。映射配置定义候选执行单元的组件与路径；运行时派发器决定哪个就绪 Task 放到哪个候选单元。这里的 Task 实例指一个 `p.task(..., grid=...)` 的 grid 元素，内含该 tile 的搬运、循环、计算和写回。

静态模式预先决定唯一候选 CU；动态模式保留候选集，直到仿真时才选择。两种模式都使用同一个事件驱动带宽引擎，所有 CU 共享 cache、带宽池和 token 控制器状态；不使用各 CU 独立仿真后拼接的方式。

## 映射配置

```python
mapping = {
    "parameters": {"M": 64, "N": 32, "K": 32},
    "roles": {"external": "dram"},
    "routes": {},
    "dispatch": {
        "mode": "dynamic",              # 或 static
        "policy": "oldest_ready",
        "units": {
            "cu0": {
                "roles": {"local": "cu0.scratch", "tensor": "cu0.matrix"},
                "routes": {"load": ["cu0.load"], "store": ["cu0.store"]},
            },
            "cu1": {
                "roles": {"local": "cu1.scratch", "tensor": "cu1.matrix"},
                "routes": {"load": ["cu1.load"], "store": ["cu1.store"]},
            },
        },
        "tasks": {
            "output_tiles": {"candidates": ["cu0", "cu1"]},
        },
    },
}
compiled = program.compile(architecture, mapping)
result = compiled.run(timeline="outputs/dynamic_gemm.html")
```

公共 roles/routes 与每个 unit 的配置合并。候选映射必须通过组件类、操作 capability、容量、计算可访问存储和路径校验；不兼容的候选是配置错误，应从该 Task 的 candidates 排除，不能静默忽略。unit 名称只是派发标识，可以对应 CU、core 或其他资源集合，不依赖 PPU/NPU 专用类型。

静态模式在 task 配置中支持：

- `"placement": "round_robin"`（默认）：按 grid 词典序轮询候选 CU；编译时确定位置。
- `"placement": {"output_tiles[0,0]": "cu0", ...}`：逐 grid 元素指定。
- Python callable：`placement(indices, candidates) -> unit_name`；JSON 映射使用前两种。

动态模式不允许指定 placement。优先选择当前驻留 Task 较少且容量足够的候选，数量相同时保留配置顺序。

## 运行时语义

1. 所有 Task 实例按 DSL 声明及 grid 词典序进入队列。
2. 派发器遍历队列，跳过依赖未完成或候选资源忙的 Task，因此后面的就绪 Task 可以先执行。
3. 对就绪 Task，检查所有容量和组件组上限，满足后一次性预留。派发记录中的 start 是驻留开始时间，计算仍需等待数据与对应 FU。
4. 同一物理 Register、Buffer、BufferCache 的 buffer 分区按实际实例累计，跨候选别名也共享容量。各计算实例在计算期间独占。所有写回和异步操作完成后统一释放，随即重试等待任务。

组件组可以设置正整数 `max_resident_tasks`，留空时仅按容量限制。对一个 Task 使用的局部存储和计算实例，所在组和所有祖先组的上限同时生效，每组只占一个名额。静态和动态派发均适用。无局部数据的纯计算 Task 如需限制同时派发数，应给计算组件所在组设置上限。旧序列化计划保留原锁语义，重新编译即可启用容量准入。C++ API v2 不支持导出驻留上限。

每个 Task 只为访问过的局部 Tensor 计费，每个 Tensor 按完整声明（含双缓冲）计一次，寄存器分别按分配粒度向上对齐。共享 Memory 的声明计一次。局部 Tensor 在整个 Task 内保留，不推断最后使用时间。非 LRU 中间暂存按完整未命中路径保守预留。

报告 `residency.peak_bytes` 给出各实例峰值字节（含全局固定分配），`peak_tasks_by_unit` 给出各派发位置的峰值驻留数，`capacity_blocked_tasks` 统计因容量不足至少等待过一次的不同 Task 数，不包含仅因名额受限的等待。派发记录还提供 `resident_bytes` 和 `resident_groups`。旧 `reserved_bytes` 仍表示各候选单份预留的最大值。

多 CU GEMM 与 Softmax 示例显式设为单驻留，以便复现原对照。Softmax 的 setup 可传入 `max_resident_tasks=None` 取消此限制。单 CU 四行合成负载上限为 1、2、4 时，预测时间分别为 28、17、14 μs。
5. Task 内的操作继续按 RAW/WAR/WAW、显式 depends、wait、stream 和资源约束运行，独立计算与搬运可以重叠。
6. 在 dispatch 模式中 stream 属于各 Task 实例内部；不同 grid 元素不会因为用了同一个 stream 名称而全局串行。跨 Task 的顺序用全局数据依赖或下面的显式依赖表达。

显式跨 Task 依赖：

```python
mapping["dispatch"]["dependencies"] = {
    "consumer[0]": ["producer[0]"]
}
```

全局 Memory Tensor 的相同区域自动推导 RAW/WAR/WAW。显式依赖允许较早入队的 consumer 等待较晚入队的 producer，内存依赖分析按显式拓扑顺序进行。读取没有初值且没有前置生产者的全局区域会报错。局部 buffer 值属于当前 Task，跨 CU/Task 通信通过全局 Memory；第一版不自动迁移仍驻留在其他 CU 本地的中间值。

## 与旧模式的关系

没有 dispatch 配置时沿用原有固定角色映射和 stream 语义，原有 API、JSON 负载不变。

dispatch 静态/动态模式统一使用现有 fluid-bandwidth 后端。旧的无共享带宽/无 LRU 简单引擎对链路延迟采用保守占用，而 fluid 后端区分传输服务与延迟，因此应在相同后端比较静态和动态，不把不同后端的差异归因于调度。

## 输出与限制

- `result["dispatches"]`：实际 Task → CU、派发时间和完成时间。
- trace、FLOP、搬运字节、cache 及 token 统计仅包含实际选择的候选。候选副本不会发起搬运、修改 cache 或消耗 outstanding。
- HTML 事件详情包含 dispatch group、实际 CU 和跨 Task 依赖。load/store/compute/barrier 分组仍保留，可展开资源实例。
- 候选共享经过校验的操作模板，同形状、同资源绑定的模板复用；每个 tile 只保存模板引用、索引和全局数据身份。派发时只为实际选中的候选生成具体任务与事件。`max_tasks` 分别限制单个 grid 和单个 tile 的展开量，不再累计候选副本。
- 仅支持顶层 Task blocks（循环放在 Task 内）；尚无抢占迁移、有限硬件队列/ROB、动态 CU 内执行单元重绑定。
- 仅实际派发的 Task 占用暂存容量，未选候选没有运行时开销。
- 不模拟硬件派发器额外延迟或面积/功耗。

## 示例与验证

`workloads/multicu_gemm.py` 构造可运行的合成 1/2/4 CU 架构、同一 GEMM 以及两种映射模式。

```powershell
$env:PYTHONPATH = "E:\ArchSearch\src"
python -B E:\ArchSearch\workloads\multicu_gemm.py --output E:\ArchSearch\outputs\multicu_gemm
```

测试覆盖计算/搬运量守恒、同构扩展、异构动态再分配、受阻任务越过、显式依赖、后置生产者、重叠资源互斥、共享带宽竞争、token outstanding、共享 LLC 命中和非法路径。示例参数为合成值，不代表实机性能。


## 共享模板与按需事件装载（2026-12-07）

编译仍逐 tile 分析实际切片和跨任务依赖，但一个 tile 的循环和内部依赖只展开一次；
其他候选复用其逻辑 workload，重新校验资源绑定。相同 workload/mapping 的校验结果缓存，
相同操作计划保存为一份模板。形状、工作量或内部依赖不同会生成不同模板，不假设尾块与整块等价。

plan 的 `tasks` 初始为空，`task_templates` 保存模板，dispatch groups 保存候选模板引用。
运行时选择 CU 后再生成任务 ID、本地数据身份、事件节点。没有被选中的候选不会装载事件。
计划可 JSON 序列化，并可重复仿真；实际任务仅写入本次运行的报告，不污染模板。
全局数据身份、共享 cache、带宽池和原有单 tile 驻留规则保持不变。

事件装载保留原始 grid 中无依赖提交的优先顺序。对照测试发现旧版 token transaction
仲裁会把未选中的候选请求纳入轮转排序；现已排除这些请求。这是调度正确性修复，
相应场景的时间可能变化，不属于单纯提速。普通共享带宽的 12 组旧版完整报告一致。

以下第一、第二轮数据记录各阶段对照；当前实现见末尾“紧凑编译与执行”。
运行仍保留实际执行事件和完整 trace，因此大输出的内存仍随实际事件数增长。
当时固定映射路径尚未优化；当前已接通紧凑执行。

一次合成 GEMM 128×128×64、16×16 tile、4 CU 动态调度对照：
- 全候选展开 4352 个操作；共享模板仅保存 4×17=68 个操作，64 个 tile 保存引用。
- JSON 计划 4,625,932 B → 121,554 B（约 38 倍缩小）。
- 开启 tracemalloc 的仿真耗时 2.303 s → 0.600 s；运行新增分配峰值约 9.38 MB → 6.40 MB。
- 两条路径的完整报告一致，预测时间均为 669.824 ns。

该对照使用当前引擎的全候选预展开参考路径；不是原版构图耗时基准，也不是实机性能数据。


## 第二轮：依赖就绪的事件展开与回收（2026-12-07）

带宽事件引擎现在先保留操作提交依赖，等操作能实际提交时，再创建其 compute、
搬运 hop、token transaction 等详细事件。它不设固定循环轮数窗口；所有满足依赖的
操作都能参与调度，因此不会限制合法的预取与多 stream 重叠。

完成事件会先通知后继，再从节点、等待计数、后继表、排序元数据中移除。
一个操作全部完成后，释放它的临时事件引用和运行时查找项。跨轮累加和双缓冲复用
仍由已经分析的 RAW/WAR/WAW 和 stream 依赖控制，不依赖历史节点对象继续驻留。
原有 trace 和报告中的任务元数据完整保留，HTML 流水图的信息不减少。

`simulation.event_expansion` 单独负责路径验证、完成事件标识和详细事件构造。
底层 `simulate_bandwidth` 的 `event_mode="eager"`、`reclaim=False` 可用于回归对照；
默认是 `"ready"` 和回收开启。`diagnostics=True` 输出创建、完成、峰值活跃和最终残留节点数。
这些开关仅影响执行实现，不应改变任何预测统计。

测试覆盖长 K 循环、双缓冲槽位覆盖、异构 CU、共享 LLC、未选候选、token 初始空桶和
outstanding 释放；四种展开/回收组合的完整报告一致，回收模式结束时节点数为 0。

32×32×2048 GEMM、2 CU、每个模板 513 个操作的测试：事件总数 5648 不变，
调度节点峰值从 5648 降至 1033，最终残留从 5648 降至 0。
与第二轮修改前保存的引擎比较，tracemalloc 峰值约 11.87 MB → 9.41 MB，
耗时约 0.966 s → 0.913 s；本例收益主要是内存，不声称有明显速度倍增。
当前 eager/ready 对照可用 `scripts/benchmark_event_expansion.py` 重现。

边界：编译期仍展开循环来验证切片和生成操作模板；提交依赖元数据仍与操作数相关，
尚不是直接执行符号循环的常数内存解释器。一次已提交搬运的 transaction 事件也仍整批生成。
保留完整 trace 时，报告内存仍与实际执行事件数相关。该阶段无共享带宽的旧 simple 后端没有改动；当前已有等价的紧凑后端。

补充稳定性检查：关闭 tracemalloc 后交替执行 6 次，全展开/不回收与按需展开/回收的耗时中位数分别约 0.202 s 和 0.201 s，基本持平。带内存跟踪的单次耗时有明显波动，不作为提速结论；本轮确认的收益是调度节点和内存减少。


## 紧凑编译与执行（当前实现）

- `workload/packed.py` 按操作结构与标量列保存无损模板。整数索引可用仿射段，浮点值只复用精确相同的值；不拟合工作量或时间。JSON plan 可直接重新加载执行。
- `workload/ordered.py` 校验 DSL 自动生成的直接 RAW/WAR/WAW、stream 和 wait 前沿，不再为每个操作构建完整祖先集合。外部 JSON 非有序 DAG 的原校验器仍保留。
- `workload/regions.py` 使用精确矩形交集/差集与索引维护读写前沿，支持部分重叠和完整初始化覆盖检查。
- `workload/relocation.py` 保守证明 task 索引是否只平移区域。只有操作量、循环次数、分配和相对别名不变才复用；不支持的表达式走普通编译，后续 tile 仍检查边界。
- `simulation/frontier.py` 用紧凑数组保存直接依赖；只为就绪操作创建提交节点。固定映射和多 CU 调度均支持，完成的事件立即回收，不增加预取窗口限制。
- 默认报告仍有完整流水与任务详情；`retain_trace=False` 省去逐事件记录并增量累计工作量和资源占用。cache、token、竞争规则不变。

边界：仍遍历必要的循环索引并保存直接依赖，独立数据区域、跨 task 元数据以及真实并发前沿并非常数内存。完整流水输出必然随实际事件数增长。超大单次搬运的 transaction 批量生成、显式复杂跨 task 依赖仍有后续优化空间。

复现当前测量：

```powershell
python -B scripts/benchmark_compact_workload.py --k 2048 --output outputs/compact-workload-benchmark.json
python -B scripts/benchmark_compact_workload.py --k 16384 --output outputs/compact-workload-large-benchmark.json
```

脚本先验证 eager 与 compact 的完整报告相同，再分别测无 tracemalloc 的运行时间中位数与开启 tracemalloc 的 Python 分配峰值；运行峰值不包含已建好的 plan。eager 是当前保留的参考执行路径，不冒充历史编译器耗时。合成架构仅用于实现回归，不代表实机校准。


## 共享区域覆盖（2026-12-08）

跨 Task 的依赖支持同一全局 Tensor 的部分重叠访问。初始化需求记录的是 Task 内先前写入尚未覆盖的输入片段，而不是整个读取对象；所有读写重叠仍用于推导跨 Task 的 RAW/WAR/WAW。先按显式依赖拓扑顺序分析，再保留原派发队列顺序。

每组携带紧凑区域视图，派发后才绑定实际全局/局部身份。平移复用时使用当前 tile 的实际边界，避免缓存失效引用首个 tile 的坐标。计算量、搬运字节和原单 Task 驻留规则不改变。
