# 负载实例

`async_vector.json` 描述异步加载、独立计算、等待、消费加载数据并回存的流程。
使用完整 tile 对象和显式工作量；实例绑定放在 `mappings/` 中。
相同 stream 按提交顺序运行，异步提交不等于数据已经可用。

`tiled_gemm.py` 提供结构化 Python 负载；`make_workload()` 返回 Program，映射接受组件实例或 ID。完整说明见 `docs/python-workload-dsl.md`。该例使用合成算力和带宽，验证接口而非校准硬件性能。
