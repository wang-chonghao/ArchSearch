# 组件类绑定的 Python 负载 DSL（第一版）

负载入口为 `archsearch.workload.Program`。它是 Python 构建器，不解析任意 Python 源码，也不执行张量数值计算。`with task(...)` 与 `with loop(...)` 各记录一次结构化 IR，索引是符号表达式，不能用 Python `if` 或普通 `for` 消费。

## 与架构的关系

- `Program.role(name, Compute)` 声明计算角色；映射选择真实 Compute 实例，其 capability 决定操作是否支持、算力以及计量单位。
- `Program.role(name, Storage, kind="memory"/"buffer")` 复用现有 Storage 类。现有项目尚无单独的 Memory/Buffer 类，不额外复制一套类型。
- `Program.role(name, Register)` 直接匹配寄存器类。
- `Program.role(name, BufferCache, port="buffer")` 使用混合组件的 buffer 分区；分区容量由映射的 `partitions` 给出。
- Cache 由搬运路径经过并由现有策略管理，不能用显式 tensor 分配固定占用 Cache。
- 路径绑定接受 Interconnect 实例或 ID；方向、连续性、端点、带宽及共享带宽组由现有架构映射验证。

角色绑定可传实例对象，也可传实例 ID。对象必须与所选架构中的实例相符。负载不包含固定算力、带宽和耗时。

## 示例

```python
from archsearch.components.models import Compute, Storage
from archsearch.workload import Program

p = Program("gemm")
dram = p.role("external", Storage, kind="memory")
local = p.role("local", Storage, kind="buffer")
cube = p.role("tensor", Compute)
load = p.route("load", dram, local, access="read")
A = p.tensor("A", (16, 16), "fp16", dram, initialized=True)
B = p.tensor("B", (16, 16), "fp16", dram, initialized=True)
a = p.tensor("a", (16, 16), "fp16", local)
b = p.tensor("b", (16, 16), "fp16", local)
c = p.tensor("c", (16, 16), "fp32", local)
ea = p.copy(A, a, route=load)  # 默认异步
eb = p.copy(B, b, route=load)
p.wait(ea, eb)
p.matmul(cube, a, b, c, operation="matmul.fp16")

compiled = p.compile(architecture, {
    "roles": {"external": "dram", "local": "scratch", "tensor": "matrix"},
    "routes": {"load": ["load_link"]},
})
report = compiled.run()
```

`matmul` 自动根据区域形状计算 `2*M*N*K FLOP`，检查矩阵维度。`accumulate=True` 时输出同时成为输入，会要求累加器已初始化。输入 dtype 和输出/累加 dtype 分别由 Tensor 保存；操作名由调用方显式选择，必须匹配实际 Compute capability。该版本不替编译器选择混合精度指令。

通用计算用 `compute(unit, operation, reads=..., writes=..., work=..., work_unit=...)`，可以描述 vector、SFU、转换、规约等组件支持的操作。`work_unit` 为 `FLOP` 或 `element_op`；工作量由算子作者按操作语义给出，不为任意操作猜测 FLOP。

## 循环、参数和切片

```python
K = p.param("K")
p.require((K % 16).equals(0), "K must be divisible by 16")
with p.task("tiles", grid=(4, 4)) as (mi, ni):
    with p.loop("reduction", K // 16) as ki:
        # ki 是符号；copy/matmul 仅记录一次。
        ...
```

参数在 `compile(..., parameters={...})` 或映射的 `parameters` 中给出；显式参数覆盖映射参数。整数索引去掉逻辑维度、保留物理区域标识；例如 `slots[ki % 2, :, :]` 表达双缓冲的两个不重叠槽位。支持单位步长的切片；不支持负索引、跨步切片和隐式广播。切片必须明确位于 Tensor 范围内。

Task/Grid 表示重复任务结构。第一版不自动分配多核，不自动为每个 task 克隆本地内存：同一个 Tensor 声明表示同一存储分配，同一个角色映射到同一实例。需要独立资源时显式声明不同角色和 buffer；需要双缓冲时显式声明两个槽位。Task 名称不会隐式引入全局 barrier。

## 依赖与执行

1. 同一 Tensor 上重叠的访问会自动补齐 RAW、WAR、WAW；部分覆盖只更新覆盖区域的前沿，未覆盖的历史读写状态继续保留。
2. `depends=[event]` 添加额外的完成依赖；`wait(event, ...)` 在指定 stream 等待完成。
3. stream 语义沿用现有引擎：异步 copy 仅保持提交顺序；同步 copy、compute、wait 阻塞后续同 stream 工作。不同 stream 的数据依赖仍然有效。
4. Event 只能引用同一 Program 中、当前词法作用域内已展开的事件；暂不支持跨 task 的 channel、广播及 token 队列。
5. 前端 IR 不写死节点时间；编译生成现有 workload/mapping/plan，复用算力、cache、共享带宽和事件仿真逻辑。

## 第一版后端边界

同一 Tensor 支持矩形区域的完全相同、互不相交与部分重叠访问。区域前沿按交集和差集分片，检查整个读取区域已初始化；多次写入的并集可初始化一个较大的读取区域，存在空洞则报错。分片只用于依赖分析，不拆计算/搬运节点，不增加工作量或字节数。容量按完整 Tensor 声明（含未访问部分）计入一次，不重复累加重叠视图；不同 Tensor 声明仍代表独立分配，没有隐式别名。

IR 保留循环，编译器遍历索引并验证区域，但操作计划保存为无损紧凑模板，重复结构和整数仿射列不重复保存为完整节点字典。运行时通过紧凑直接依赖索引只创建就绪操作，并回收完成节点。默认 `max_tasks=10000` 仍是显式的安全限额；长循环可通过 `compile(..., max_tasks=1000000)` 调高。该实现不是常数内存的符号循环解释器，索引、独立数据区域和真实并发前沿仍随负载增长。

`workloads/tiled_gemm.py` 是 16×16 tile、32×32×32 默认矩阵的完整例子，M/N/K 必须整除16，不会忽略尾块。程序也可描述其他合法矩形切片，支持跨多次访问的部分区域覆盖；跨步、负索引及任意地址别名仍不支持。

## 运行

PowerShell：

```powershell
$env:PYTHONPATH = "E:\ArchSearch\src"
python -B E:\ArchSearch\workloads\tiled_gemm.py
```

也可使用现有 `Simulator(instance).plan(program, mapping)` / `.run(program, mapping)`。CLI 原有 Python 负载入口 `make_workload()` 现在可返回 Program；JSON v1 负载保持兼容。

该示例使用合成架构（不是 PPU 校准值），预期计算量为65536 FLOP、local 总容量占用2048 B；当前后端预测时间约0.058984 µs，只用于回归验证。运行时不分配真实 Tensor 数组，也不验证数值正确性。

## 导出 HTML 流水图

```python
compiled = program.compile(architecture, mapping)
result = compiled.run(timeline="outputs/gemm_timeline.html")
# 也支持 Simulator(instance).run(program, mapping, timeline="outputs/gemm_timeline.html")
```

已有结果可直接导出，无须重新仿真：

```python
from archsearch.simulation.timeline import write_timeline
write_timeline(result, "outputs/gemm_timeline.html")
```

命令行在 `simulators/run.py run` 的原有参数后加 `--timeline outputs/gemm_timeline.html`；`--output` 仍保存 JSON，两者必须是不同路径，不能覆盖输入或架构实例文件。

HTML 内嵌 trace、任务元数据、样式和脚本，无 CDN 依赖。纵轴为实际记录的资源，横轴自动选择 ns/µs/ms；支持缩放、搜索、提交/同步事件开关，点击事件查看 tile/循环索引、工作量、搬运字节和完成依赖。重叠事件按子行排列；多资源事件可同时出现在多行，不能将这些行的时间累加。图中不虚构未记录的存储占用或依赖；旧版结果没有任务元数据时仍显示时间线，但无法显示依赖详情。

当前示例输出：`outputs/workload_dsl/tiled_gemm_timeline.html`。内嵌浏览器可能禁止 `file://` 协议，可在本机浏览器打开 HTML 文件。

启用映射配置的 `dispatch` 后，现已支持顶层 Task/Grid 的多 CU 静态绑定与运行时动态派发，详见 `docs/task-dispatch.md`。上文固定角色绑定的单实例行为仍适用于没有 dispatch 的旧模式。

固定映射与 dispatch 均使用紧凑模板和就绪事件执行。dispatch 还复用经过平移不变性证明的 tile 模板，避免重复编译各候选和相同形状 tile。详见 task-dispatch.md。

大型设计空间探索可用 `compiled.run(retain_trace=False)`，保留预测时间、工作量、资源带宽/占用、cache 和 transaction 统计，省去逐事件 trace、任务详情与带宽分配快照；此结果不能导出流水图。默认保留完整 trace，与 `timeline=...` 兼容。


## 部分区域的例子

```python
p.copy(source[:128], buffer[:128], route=load)
p.compute(valu, "add.fp32", reads=[buffer[:64]], work=64, stream="first")
p.compute(valu, "add.fp32", reads=[buffer[64:128]], work=64, stream="second")
```

两个计算均等待整块搬运完成。若分两次写入 `buffer[:64]`、`buffer[64:128]`，读取 `buffer[:128]` 等待两次写入；若只写入 `buffer[:63]` 和 `buffer[64:128]`，则因空洞拒绝编译。一个计算同时读取和写入某区域时，先验证输入初始化，不会用自己的输出满足输入。

固定映射与静态/动态多 CU 均使用相同区域代数。跨 Task 的共享 Memory 依赖在显式依赖的拓扑顺序中推导；Task 内已产生的区域从外部初始化需求中扣除。局部 buffer 仍按原规则独占并在每个 Task 重新建立逻辑数据身份。

Cache 继续采用整对象命中近似：写入子区域会使所有重叠的缓存对象失效，也阻止旧的在途读取回填失效数据；不相交对象保留。当前不把已缓存的大区域自动拆成子区域命中，也不合并多个缓存对象满足一次读取。区域依赖完整性与 cache 子区域命中精度是两个独立问题。

区域碎片数量取决于访问边界，复杂交错访问仍可能增加分析成本；实现不按元素展开。测试见 `tests/unit/test_region_dependencies.py`，包括逐元素参考对照、多维空洞、部分覆盖、跨 CU、模板平移与重叠缓存失效。
