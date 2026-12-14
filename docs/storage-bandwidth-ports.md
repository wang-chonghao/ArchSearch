# 存储组件的带宽端口

在 memory、cache、buffer、buffer_cache、register 的组件配置中增加可选 `ports`。每个端口只描述：

- `bandwidth`：读写合计的最大总带宽，单位 B/s，正数。
- `policy`：`static`、`dynamic` 或 `token_bucket`。
- `links`：归属此端口的连线实例 ID。
- `parameters`：可选的策略参数。

例如，在 LLC 组件中添加以下字段（引用的连线必须已经存在）：

```json
"ports": {
  "hbm": {
    "bandwidth": 3200000000000,
    "policy": "dynamic",
    "links": ["hbm_llc"]
  },
  "cores": {
    "bandwidth": 6400000000000,
    "policy": "static",
    "links": ["llc_core0", "llc_core1"]
  }
}
```

`hbm` 和 `cores` 是独立的总预算。连线继续定义 `src`、`dst`、方向带宽、读写共享方式与 latency，不需要增加端口反向引用。同一端口的所有连接统一采用端口策略；同一存储实例上的同一条连线不能加入两个端口。允许源存储和目标存储分别对同一连线设置端口限速，两端预算及连线自身上限同时生效。

存储原有的 `bandwidth` 仍是该组件整体访问上限，端口不会覆盖它。例如 LLC 整体带宽小于两个端口之和时，整体带宽仍可能成为共同瓶颈。`ports` 不创建新搬运节点，不改变拓扑路线。

## 分配单元和策略

默认按连线对端组件所属的直接组件组分配份额；无组时使用对端组件 ID。同一组的多条连线共享一份。需要按更高层 CE/Core 归并时，在 `parameters.units` 中显式指定每条连线的分配单元：

```json
"parameters": {
  "units": {"llc_core0": "core0", "llc_core1": "core1"}
}
```

- `static`：整个运行期间按启用单元数均分。默认启用端口内所有单元；可通过负载 mapping 的 `active_units` 配置选择，例如 `{"llc:cores": ["core0"]}`，其中 `llc` 是存储 ID。不会自动按当前有请求的单元数调整。
- `dynamic`：按当前有请求的单元数均分，单元内请求继续平分。请求开始/结束时更新，不逐周期轮询；受其他瓶颈限制后剩余的份额不会迭代重新分配。
- `token_bucket`：`parameters` 必须包含 `burst_bytes`，可指定 `initial_tokens_bytes`。更多参数及 tile/transaction 差异见 [token bucket 文档](transaction-token-bucket.md)。端口 `bandwidth` 提供补充速率，桶容量不能仅由带宽推断。当前 transaction 模式要求每个搬运 hop 只关联一个带策略的预算；不支持同 hop 多个 transaction 预算组合，编译负载时会拒绝。

## 加载与仿真

加载时一次性校验并将端口编译为已有带宽资源，内部资源 ID 为 `存储ID:端口名`。执行计划保存资源引用，仿真过程中不重新遍历端口或搜索连线。ArchDSL 模板展开会限定连线 ID 和显式 units 的作用域。

JSON 生成实例保留组件 `ports` 字段。Python 架构模型的 `bandwidth_ports` 保存配置，内部 `shared_bandwidth` 保存已编译预算；现有组件 `.ports` / 架构 `port_aliases` 是类型化连接端点，不因这个扩展改变。它们不是带宽预算端口。当前 C++ 导出仍拒绝带策略的架构，避免静默丢失策略。

所有负载统一采用事件引擎：计算实例在当前任务结束前不能执行另一项计算；搬运先消耗字节服务时间，再等待 latency，后者不继续占用链路带宽。新增无关端口不会触发全局后端切换。这会修正旧的无策略场景中 latency 占用带宽的时间，以及部分旧 trace 事件名称；不是逐位保持旧结果的改动。

旧的顶层 `shared_bandwidth` 仍可读取。不要在旧字段与端口中重复声明同一预算；相同连线集合的重复声明会被拒绝。网页存储属性区提供带宽端口 JSON 编辑入口，下载配置保留这些字段，删除连线时清理对应引用。已有预设不自动迁移其旧策略。

## 回归验证

`tests/unit/test_bandwidth_ports.py` 检查总带宽约束、源/目标同时限速、无关端口不改变 trace、策略选择、非法引用、模板展开和生成实例重载。两条独立 1024 B 搬运共享 1.024 GB/s 端口、每条链路 latency 1 us 时总时间为 3 us；端口提升至 2.048 GB/s 后为 2 us。
