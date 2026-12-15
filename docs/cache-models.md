# Tile 缓存与写策略

Cache 和 BufferCache 的 cache 分区采用同一组策略。新建组件的默认设置如下。

```json
{
  "id": "L2",
  "type": "cache",
  "capacity_bytes": 1048576,
  "bandwidth": {"read": 1e12, "write": 1e12, "shared": true, "total": 1e12},
  "replacement_policy": "lru",
  "write_policy": "write_evict",
  "write_allocate_policy": "no_write_allocate"
}
```

网页的组件属性区可选择三项策略。现有架构中成对的 `hit_policy` 和 `miss_policy` 是兼容元数据，仍校验名称与组合，不决定运行时写行为。仅使用旧字段且没有指定替换策略的配置继续采用 `always_miss`，避免改变已有预测。旧的已编译计划需重新编译才能使用新策略。C++ API v2 仍不支持 LRU，带 LRU 的仿真请选择 JSON 实例。

| 字段 | 候选值 | 行为 |
|---|---|---|
| replacement_policy | lru | 全相联，按字节容量淘汰最近最少访问的 tile |
| replacement_policy | always_miss | 不驻留，仅允许默认写策略 |
| write_policy | write_evict | 向上一级写入并失效本级副本，仅搭配 no_write_allocate |
| write_policy | write_through | 更新命中的副本，同时向上一级写入 |
| write_policy | write_back | 命中或分配时保留脏副本，写请求在本级停止 |
| write_allocate_policy | no_write_allocate | 写未命中继续向上一级搬运，不分配 |
| write_allocate_policy | fetch_on_write | 写未命中分配，完整覆盖免补读，部分覆盖补读整个 tile |

读请求从最近的 Cache 向上查找，跳过命中位置以上的搬运。未命中时，在搬运完成后填充经过的、可容纳整块的 LRU Cache。超容量或零容量跳过分配。LRU 只负责替换，命中依据为数据标识及其有效状态。

## 部分覆盖

默认把每个访问区域作为完整 tile。没有更大分块信息时，仿真器不会从整个矩阵尺寸猜测补读量。可给 Python DSL 的 Tensor 指定缓存 tile 形状。

```python
x = p.tensor("x", (32,), "fp32", mem, initialized=True, cache_tile_shape=(16,))
```

每块 16 个 FP32，共 64 B。首次写 x[:8] 向 Cache 发送 32 B。采用 fetch_on_write 时，先通过实际反向读链路补读 64 B。首次读 x[:8] 同样从上级取 64 B，返回请求的 32 B。写 x[:16] 完全覆盖，免补读。尾块按实际范围裁剪。一次访问需位于一个缓存 tile 内，跨块请拆成多个搬运。反向补读要求每跳存在唯一可读连线，缺失或歧义会报错。未显式指定缓存分块时，重叠覆盖不能直接丢弃未写回的部分脏数据，遇到无法合并的情况会报错。

## 写回与时间

脏块保存原写路由中通往上级的部分。淘汰时按完整 tile 产生真实搬运，继续应用上一级的写策略。清洁块淘汰免费。补读和写回复用链路、带宽端口、延迟及 token 控制器。触发淘汰的操作等待写回完成，多个连带写回串行处理。流水中 read_fill 和 fetch_on_write 归入 load，writeback 归入 store。

默认不在算子结束时强制刷回。报告中的 dirty_bytes 是未刷回的驻留字节，不能把该时间理解为全部结果已到达 HBM。每次仿真从空缓存开始。报告另有 write_hits、write_misses、fetch_bytes（写分配补读）、writebacks 和 writeback_bytes。hits 和 misses 统计读查找。

本模型采用整块、事件级更新，未建模字节有效掩码、Lazy Fetch On Read、MSHR 合并或多核一致性协议。映射应让共享数据的读写经过其脏副本所在层级。

可通过 `python -m unittest tests.unit.test_cache_writes tests.unit.test_cache_bandwidth` 验证。
