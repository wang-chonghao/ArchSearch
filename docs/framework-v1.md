# 基础框架 v1

本版实现组件/架构解析、负载依赖、映射校验和绑定计划输出。**尚无 Cache 状态机、事件仿真、
Roofline 计算器或图形前端**；计划输出的 `validated_not_simulated` 不代表已得到硬件预测结果。

## 输入与接口

使用标准 JSON，不依赖 YAML、SDK 或第三方运行库。根 schema 分别为：

- `archsearch.architecture.v1`：components、compute_access、可选 shared_bandwidth。
- `archsearch.workload.v1`：data、tasks。
- `archsearch.mapping.v1`：architecture/workload ID、placements、partitions、routes、bindings。

属性严格检查，未知字段、重复 JSON key、无效引用及不支持的单位报错。
容量、数据大小使用整数 byte，bandwidth 使用 byte/s，latency_seconds 使用 second。
Compute 的每项操作采用 `{rate, unit}`，unit 为 `FLOP/s` 或 `element_op/s`。
v1 不接收需要时钟换算的 cycle 参数，也不推断 dtype 峰值。

```python
from archsearch.architecture import Architecture
from archsearch.dsl import Workload
from archsearch.io import read_json
from archsearch.mapping import build_plan

architecture = Architecture.from_dict(read_json("architectures/synthetic.json"))
workload = Workload.from_dict(read_json("workloads/async_vector.json"))
plan = build_plan(architecture, workload, read_json("mappings/async_vector.json"))
```

示例所有数值均为合成参数，不是 H100/PPU 的硬件参数。规范字段可参考这三份可运行输入。

## 读写带宽

所有 `bandwidth`、`buffer_bandwidth`、`cache_bandwidth` 及共享池带宽采用同一种对象：

```json
"bandwidth": {
  "read": 100000000000,
  "write": 50000000000,
  "shared": true,
  "total": 100000000000
}
```

单位均为 byte/s。`read`、`write` 是各方向上限，允许不对称；0 表示禁用该方向，不能同时为 0。
`shared` 必须为布尔值。为 true 时必须给出正数 `total`；为 false 时禁止 `total` 字段，读写独立。
对实际读写速率 r、w，同时满足 `r <= read`、`w <= write`，共享时再满足 `r + w <= total`。
total 可进一步收紧单向上限；不要求它等于两个峰值之和。不建模读写切换开销。
例如上例写流量已占 40 GB/s 时，读最多 60 GB/s；独立读写时仍可读 100 GB/s。

这是开发期 schema 的显式更新：旧 scalar bandwidth 不再接受，不猜测它代表单向还是合计峰值。
示例已迁移；旧 route 还需补充下面说明的 `access`。

### 方向与共享范围

- 存储读写以该实例为参照：读出数据占 read，写入数据占 write。计算任务的操作数和结果也遵守此规则。
- 链路 `src -> dst` 始终表示 payload 流向。route 的 `access: read/write` 显式选择链路的事务类别，
  如 load/read、store/write；它不反转 src/dst，也不改变源读、目的写。无自然 load/store 含义的复制
  需在映射中按硬件通道约定选择类别，不能从实例名称或 async 开关猜测。
- 多条链路共用一个物理端口时，在架构 `shared_bandwidth` 中声明成员和同样的带宽对象。
  池中的 read、write 分别约束所有成员该类流量的合计；shared 再决定两类合计是否受 total 约束。
  因此两个反向链路不会因为各自 shared=true 就自动共享一份预算，必须引用同一个池。
- BufferCache 的 buffer/cache 各有带宽对象；可选 `shared_bandwidth` 是两侧共同的额外预算。
  两侧共享与读写共享是两个独立维度，不由容量共享推断。

计划对源记录 read、目的记录 write，中间 Cache 保留 read/write 潜在动作并标记 `policy_dependent`。
后续运行时应在命中、填充、写入、回写时选择实际动作和字节量，并检查所选方向是否启用。
不能把两种潜在动作当作每次都发生，也不能把潜在源访问当作必然访问 HBM。
当前已校验显式端点、计算操作数、链路和共享池所必需的方向；Cache 策略决定的运行时动作尚不执行。
同一物理资源在不同任务计划中的 resource ID 相同，带宽对象只是描述，不能据此创建每任务独立预算。

## 组件与装配

Compute 的操作表只是实例能力与对应速率，操作工作量由负载显式给出；本版不自动从形状计算
matmul 或 reduce 工作量。一个实例只有一个执行资源标识，复制实例不会共享运行状态。

BufferCache 自动导出 `id.buffer` 和 `id.cache` 两个逻辑端点。映射必须明确指定两侧实际容量，
检查各自范围、总容量及 Buffer 数据驻留。两侧共享带宽可由 `shared_bandwidth` 明确给出。

Interconnect 是有方向的 src/dst 连接。装配级 shared_bandwidth 是具名的链接集合及读写预算；
多个独立链路可以共同竞争一个出口。同一次路径若多次使用同一预算，计划保留成员链接，
后续服务模型需按实际访问次数累计，而非只取一份字节量或重复创造预算。

`compute_access` 位于装配层，声明计算实例可访问哪些 Buffer 端点；它不增加带宽。
首版计算要求操作数和结果显式驻留 Buffer，不能把放在 Memory 中的数据直接作为免费计算输入。

## 负载与异步完成

每个 data 是一个完整 tile 对象，包含 size_bytes 和 initialized。当前不支持重叠别名、子区间
写入或自动切 tile。数据范围更细时需拆成多个对象；initialized 表示开始前已有有效数据。

任务包含 id、kind、stream、depends。kind 为 compute、transfer、wait。
`depends` 始终表示等待任务完成，而不是仅等待提交。列表定义各 stream 内的提交顺序。

- async transfer：在自身依赖满足后提交，不阻塞同流后续无依赖任务；生成独立完成标记（任务 ID）。
- sync transfer、compute、wait：完成前阻塞本 stream 后续任务，不阻塞其他 stream 或整个 CU。
- wait 的 `for` 引用完成标记；等待会转化成明确的完成依赖。

计划分别保留 `submit_after` 与 `completion_dependencies`。仿真器必须遵守两类事件，不能将
提交顺序误当完成顺序。未等待的异步结果若被读取、或未结束的旧数据被覆盖，将在依赖检查中拒绝。
也可直接在消费者的 depends 中引用 producer，表达等价的局部完成等待。

示例 load_A 与 independent 没有完成依赖，允许后续仿真重叠；add 等待 wait_A，而 wait_A
等待 load_A。将异步开关改成同步会改变同流完成依赖，不会修改存储路径的物理能力。
此版没有按设备限制异步指令子集；硬件专有的模式/路由能力限制是后续映射策略扩展。

## 映射与计划

placements 必须覆盖所有数据对象，bindings 必须覆盖全部 compute/transfer 任务。
计算 binding 指向 Compute；搬运 binding 指向具名 route。
route 包含 `access`（read 或 write）并显式列出 link ID，消除同一对端点有多条连接时的选择歧义；校验方向、连续性和端点匹配。
首版只允许 cache 作为中间存储层。中间 Buffer 需要独立的驻留对象和搬运任务。

当前容量检查采用**静态非别名预留**：同一 Buffer/Memory 上所有被映射对象的大小相加。
尚不根据生命周期复用空间，因此合法的复用调度也可能被拒绝；不能把当前校验称为完整活跃区间分析。
Cache 自动管理的数据不做静态 pinning，也不把 cache 容量算作 Buffer 可用容量。

`potential_path`、`potential_constraints`、`cache_policies` 保留潜在层级和资源约束。
计算计划也保留操作数存储的潜在读写约束，当前不推导实际操作数重读次数。
它们不是实际访问统计，不能直接把每个任务字节数累加到所有层级后声称是 HBM 流量。
Cache 的命中截断、填充/替换、脏回写、实际路径服务仍待运行时实现。

Compute 计划中的 exclusive_service_seconds 仅为该操作 work/rate 的独占服务需求，
不是任务完成时刻或整个算子的预测时间。

## 策略扩展

`CachePolicies` 注册具名 `CachePolicy`，策略包括 phase、兼容 family 与纯决策函数。
已实现一对字节区间写回策略：`writeback_hit`、`allocate_miss`，返回 fetch/allocate/dirty 意图。
read miss 请求下层并填充；完整覆盖所请求区间的 write miss 直接分配该区间并置脏。
不建模 cache line、读独占事务或硬件一致性协议。这些是本模型假设，不代表特定 GPU/PPU 行为。

策略不会自建一份独立缓存状态；容量检查、替换与脏回写由未来统一的 Cache 运行时管理。
目前没有 LRU 实现，也不会把未实现的 LRU 名字注册成可用行为。
传输策略目录仍是扩展位置；当前路由直接来自声明式映射，没有动态 Python 函数加载。

## 运行和测试

在项目根目录的 PowerShell 中：

```powershell
$env:PYTHONPATH = "$PWD/src"
python -B -m archsearch validate --architecture architectures/synthetic.json --workload workloads/async_vector.json --mapping mappings/async_vector.json --output outputs/async_vector.plan.json
python -B -m unittest discover -s tests -t . -v
```

这只为当前 shell 设置模块路径，不改全局环境。也可在自己的虚拟环境中安装项目。
CLI 失败退出码为 2，不覆盖输入文件；结果带输入 SHA256。
测试包含正例、无效配置、异步时序错误、读写冲突、容量/路由/能力校验及 CLI 系统流程。

## PPU 迁入补充

普通 Buffer、Memory、Cache 现支持可选 latency_seconds（默认 0），表示不含字节服务的增量访问延迟。
计划以 potential_storage_latency_seconds 保留非零项；尚未执行时序仿真。
新增 writethrough_hit / writethrough_miss 策略对，表达读取未命中填充、写入向下转发并失效的意图。
CacheAction 的 forward_write / invalidate 默认 false；运行时尚未实现这些动作。

## Register 基本组件

已增加独立 Register 类型：容量必填，逻辑字长、分配粒度、带宽与延迟可选；未知值不当作零。
组件目录提供 register:data 读写端口。详见 [Register 属性与语义](register-component.md)。
