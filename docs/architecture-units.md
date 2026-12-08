# 基础组件与属性定义（按用户约定修订）

日期：2026-12-03。设计草案，尚未实现运行模型或冻结序列化 schema。
本版替代此前较细的组件清单；首版不建模 cache line、warp scheduler 或指令发射流水。

## 1. 基础组件

| 类型 | 必需的语义属性 |
|---|---|
| Compute | 操作能力表：计算 + dtype → 对应吞吐率 |
| Cache | 容量、读写带宽与共享约束、hit_policy、miss_policy |
| Buffer | 容量、读写带宽与共享约束 |
| Memory | 容量、读写带宽与共享约束 |
| Interconnect | src、dst、读写带宽与共享约束、latency |
| BufferCache | 总容量、buffer/cache 容量范围、两侧带宽与 cache 策略 |

实例都有唯一 id、type 和可选说明。单位及参数来源使用公共约定/元数据表达，不给每个实例重复
添加大量属性。显示名称不决定组件行为。CU/CE/Chip 是组合与实例化层级，不额外产生算力或带宽。

## 2. Compute：由操作能力表决定用途

不分别实现 Cube、Vector、SFU 等不同基础类型。用户可以创建任意数量的 Compute 实例，
实例的 operations 表决定它支持的计算及每种计算的算力。例如：

```text
compute.cube0   : matmul.fp32、matmul.fp16
compute.vector0 : add.fp32、mul.fp16
compute.vector1 : exp.bf16、div.fp32
compute.convert0: cast.fp32.fp16、cast.bf16.fp32
compute.reduce0 : reduce.sum.fp32、reduce.max.fp16
```

每项配置分别给出吞吐率，不由名字、dtype 位宽或其他操作的峰值推导。
vector1 在此例中承担特殊函数计算，但名字不必叫 sfu。

### 工作量与单位

操作定义放在 DSL 的操作定义层：负责语义、dtype 签名、工作量计算及单位，不放入组件实例。
组件只提供该操作的吞吐率。

- matmul 可用 FLOP/s；工作量按指定的矩阵乘语义计算，例如普通稠密矩阵乘 2MNK。
- add/mul/div/exp/cast 可统一用元素操作/秒，计数不依赖 warp 或机器指令编码。
- 若 fma 使用 FLOP/s，按每元素 2 FLOP；不能直接与元素操作/秒的数值混用。
- reduce.sum/max 需指定轴、独立输出组与元素数；以二元运算吞吐率描述时，每组 n 个元素对应
  n−1 次归约工作。不把一次任意长度规约计作一个固定成本操作。归约的依赖/重叠仍由负载模型保留。
- 精度转换写明源与目的 dtype。matmul 的累加精度由操作签名/定义明确，不能混用不同累加类型的峰值。

属性值可以统一采用 {rate, unit}，或在固定操作定义中约定单位后仅填写 rate；具体编码后续确定。

### 实例数量与并行能力

一个实例代表一份独立执行资源。该实例的所有操作共用其服务能力，不能让 add 和 mul 各自同时
取得同一实例的满速。独占服务量按 work/rate 计算，不同操作在同一实例上归一化竞争。

多个实例可独立服务多个就绪任务，表达并行/多发能力，不引入 warp 发射调度器。
每个实例填写的是单实例吞吐率：复制实例会增加资源；如果只是把原总算力拆成两组实例，必须相应
拆分每个实例的吞吐率。重复的 id 非法。
一个 tile 能否分配给多个实例由映射明确决定，不能自动让不可拆分任务获得所有实例算力。

## 3. Cache、Buffer、Memory

Cache 属性：capacity_bytes、bandwidth、hit_policy、miss_policy。
策略字段只存注册名称，实现位于 `src/archsearch/policies/cache/`。
策略负责相应的命中服务、miss 填充/绕过、替换、写入与回写行为；写操作也必须有明确规则。
策略名称未知、组合不兼容或未实现时拒绝运行，不静默选择默认硬件行为。

**首版不建模 cache line**。以有效字节/区间管理容量和数据有效性，不隐式按 64/128 B 等粒度取整。
部分覆盖、重复读取和写入有效范围仍需正确处理。容量不足时不能仅修改命中率，必须按策略处理
替换及必要流量。有限在途请求、MSHR、bank、组相联等暂不作为基础属性。

Buffer 和 Memory 属性均为 capacity_bytes、bandwidth。
它们的区别是用途和数据管理语义：Buffer 显式安排 tile 驻留与复用，Memory 作为存储地址与容量边界。

bandwidth 是 `{read, write, shared, total?}` 对象，单位为 byte/s。read/write 给出各自上限，
shared 指定读写是否共享；为 true 时必须给出合计上限 total，为 false 时禁止 total。
任一方向可以为 0（禁用），不能两者均为 0。读写共享时满足 `r + w <= total`，并继续满足各自上限。
源存储服务读，目的存储服务写；中间 Cache 的读服务、填充写入等须按策略确定。
具体配置与校验说明见 [基础框架 v1](framework-v1.md#读写带宽)。
初版可见传输延迟统一由互连 latency 表达；不再偷偷加入旧模型中存储层的固定延迟。
若后续需要区分 cache lookup 与链路传播，应显式扩展，避免重复计费。

## 4. Interconnect：有性能属性的连接实例

每个实例包含 src、dst、bandwidth、latency_seconds。
src/dst 引用实际存储实例，或 BufferCache 导出的 buffer/cache 逻辑端点。

首版连接有方向：src → dst；反向数据移动使用明确的反向连接。
链路的 read/write 是显式映射的事务类别，route.access 选择类别，不能从箭头或组件名称猜测。
src/dst 不因 access 改变。两个反向连接是否共用带宽由装配中的共享池表达；
每个链接自身的 shared 标志只约束该链接内的读写，不能自动合并两个链接。
多条分支连接若共用一个物理出口，也应共享总上限，不能通过每条边的峰值叠加得到虚构的带宽。
共享约束属于装配模型，不要求用户为每条普通连接填写额外字段。

同一次搬运同时受源存储、路径和目标存储的带宽限制；单段独占稳态速率不能超过这些上限的最小值。
这些上限不是各收取一次串行搬运时间。多跳路径的分段/流水方式由传输策略明确指定。
首版描述 payload 数据流，不模拟请求包、credit 或 flit。

Compute 的操作数/结果驻留位置由映射指定。仅连接存储还不足以确定计算在哪个实例消费哪些数据；
映射需验证可访问范围。暂不强制增加逐计算端口的细粒度连线和端口容量模型。

## 5. BufferCache：一份存储容量的两种用途

该组件对外导出 `id.buffer` 和 `id.cache` 两个逻辑端点，但只有一份物理总容量。

必要属性：

- capacity_bytes：物理总容量。
- buffer_capacity_range / cache_capacity_range：两侧允许的容量范围。
- buffer_bandwidth / cache_bandwidth：两侧各自的读写带宽对象。
- hit_policy / miss_policy：cache 侧的命中与 miss 策略名称。

一次评估还需选择明确的 buffer_capacity 和 cache_capacity，满足各自范围，并满足：

```text
buffer_capacity + cache_capacity <= capacity_bytes
```

不能只给范围后默认两侧都取最大值。首版采用单次评估期间固定划分，搜索时改变划分。
运行期间动态调整容量与其数据迁移成本留待后续。

容量共享不自动意味着带宽共享。如果两侧还争用同一物理带宽，在组件中额外声明 shared_bandwidth
带宽对象，约束两侧各类访问合计；该对象内的 shared 再决定读写是否共享 total。
否则只有分别声明的两侧约束。结果需记录采用的带宽共享假设。
Roofline、驻留检查与容量统计都只统计一次物理容量，不能把两个逻辑视图当作两份独立 SRAM。

## 6. AIU / 异步搬运：首版作为能力与执行语义

**暂不将 TransferEngine 作为必需的基础组件。** AIU 是特定架构机制，通用模型首先描述
“哪些搬运路径支持异步提交和完成等待”，不把所有 DMA 与 AIU 认作同一种硬件实现。

建议区分两个位置：

1. 架构能力/传输策略：声明支持同步/异步搬运及适用路径、目的端点。
2. 负载/映射中的搬运任务：选择 mode、路由，并显式表达提交、等待、消费和缓冲复用的依赖。

因此“支持 async”不是“自动把全部搬运异步化”。若架构不支持所请求的模式，明确报告，
不能静默改变任务语义。组件属性只引用策略名称，通用传输策略实现预留在 `policies/transfer/`。

异步搬运仍对实际经过的 Memory、Cache、Buffer 和 Interconnect 计费。
Cache 命中可能截断对下层的访问；经过某层是否分配/填充容量由其策略决定，不能认定每次都
访问 HBM 或必然占用沿途每层 cache。AIU 不额外创造一份 HBM/互连带宽。

同步模式约束发起任务的执行序列，不能直接把整个 CU 或所有 Compute 实例设为阻塞。
异步模式允许没有数据依赖的工作继续，但消费者必须等到数据可见，覆盖缓冲必须等到旧数据消费结束。
没有预取、独立工作或足够缓冲时，即使支持异步也不应凭开关获得加速。

现有 GTSim 的 `copy_operations` 仍通过存储访问路径计费，并使用提交/等待组保留异步依赖；
其当前语义前端还选择异步 l2 路径与同步 kvd 路径。这是现有模型的配置处理，
不是所有 PPU 版本都具有相同路由和 cache 分配行为的硬件保证。
ArchSearch 应由架构/路径策略描述这种差异，不能在通用代码中写死 AIU → 某层 cache。

将来需要探索独立搬运引擎数量、命令吞吐、最大在途量或引擎自身带宽时，再加入可选的引擎资源。
增加该资源也仍需与原数据路径资源共同约束服务，不能替代或重复生成它们。

## 7. 当前落地范围

基础框架已实现 Compute 操作能力表、存储/连接属性、BufferCache 容量校验、具名 Cache 策略接口，
以及负载与独立映射的解析和计划生成。具体已支持字段和限制见 [基础框架 v1](framework-v1.md)。
尚未实现 Cache 运行状态、事件仿真与 Roofline；不引入 warp、cache line、MSHR 或逐指令模型。

## Register 基本组件

已增加独立 Register 类型：容量必填，逻辑字长、分配粒度、带宽与延迟可选；未知值不当作零。
组件目录提供 register:data 读写端口。详见 [Register 属性与语义](register-component.md)。
