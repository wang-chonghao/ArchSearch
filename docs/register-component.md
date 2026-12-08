# Register 基本组件

Register 是独立的 type=register 和 Python Register 类。
实现复用通用存储端点与容量检查；不因此与普通 Buffer 混为一类。
图形组件目录新增 register，原生 C++ 同时区分 ComponentKind::Register 和 StorageKind::Register。

## 属性

| 属性 | 要求 | 含义 |
|---|---|---|
| id | 必填 | 实例名称 |
| type | 必填 | register |
| capacity_bytes | 必填，正整数 | 整个寄存器文件的物理容量 |
| word_bytes | 可选，正整数 | 逻辑寄存器计数单位；不是物理访问宽度 |
| allocation_granularity_bytes | 可选，正整数 | 每个独立驻留对象的容量分配粒度 |
| bandwidth | 可选 | read、write、shared、total，沿用现有读写预算定义 |
| latency_seconds | 可选，非负数 | 不包含字节服务时间的增量访问延迟 |

可选属性省略或为 null 都表示未建模。带宽未建模不代表硬件无限带宽；
延迟未建模不同于显式配置 0；未知分配粒度不自动采用 word_bytes。

已知 word_bytes 时，capacity_bytes 必须能整除它，register_count 由两者推导。
register_count 是只读派生值，不重复作为配置输入。
分配粒度不能超过容量；word_bytes 已知时，粒度必须是字长的整数倍。
静态驻留校验按每个数据对象分别向上取整；动态分配和生命周期复用尚未实现。

端口是 register:data，支持读和写，两种访问引用同一个 storage:<id> 资源。
通过 bandwidth 可声明不对称读写速率、独立预算或共享总预算。
端口数量、bank 数、bank conflict、WE 内部分配方式当前不建模，也不从字长推断。

所属 CU/CE 由组件组决定；计算单元的可访问范围由 compute_access 决定，不再重复放 owner 字段。

## 例子

    {
      "id": "register",
      "type": "register",
      "capacity_bytes": 524288,
      "word_bytes": 4
    }

对应 131072 个逻辑寄存器，带宽、访问延迟和分配粒度未建模。
如有已知参数，可独立添加 bandwidth、latency_seconds、allocation_granularity_bytes。

## PPU 1.5

每个 CU 增加一个 512 KiB Register，共 39 个。
容量和 4 B 逻辑字长分别来自 register_bytes_per_cu 和 register_estimate_word_bytes。
后者是源模型的计数口径，不是确认过的物理寄存器端口宽度。

VALU/SFU/SHFL 访问本 CU 的 Register；CUBE 保留原 tile 级 TSM 访问并增加 Register 访问。
因此可以绑定预驻留在寄存器中的计算，但尚未配置 KVD/TSM↔Register 的独立搬运通路。
这不代表搬运免费或可跳过，完整搬运模型仍待后续实现。

## 输出与原生类型

计划中的 bandwidth=null 和 potential_storage_latency_seconds 中的 null 保留未知状态；
unmodeled_register_properties 列出未建模属性，不能把这些条目当成已校准的时间模型。

C++ 原生架构 API 升为 2：
- bandwidth_modeled / latency_modeled 区分未知与已设置。
- word_bytes / allocation_granularity_bytes 用 Optional<uint64_t> 表示。
- 未知字段的数值占位不可直接计费；必须先检查有效标志。
- 改变了 Storage 布局，已有原生调用方与架构库需一起重新编译。
