# PPU 1.5 架构实例试迁入

本实例迁入 GTSim 当前 basic tile 配置的组件、峰值、容量、带宽和拓扑，不宣称与 GTSim
性能预测等价，也没有使用真实 PPU 重新校准。本轮没有修改 GTSim 仓库。

## 来源与再生成

来源固定在 GTSim 提交 03d2a1a1da4f1b40afa53c21294c436b6b6cfac9。
原始配置、参数解释、缓存/NoC 行为代码和校准说明已冻结在
[architectures/ppu15/source](../architectures/ppu15/source/manifest.json)；
逐文件 SHA256、数值转换、操作来源和缺口在
[provenance.json](../architectures/ppu15/provenance.json)。

    $env:PYTHONPATH = "$PWD/src"
    python -B scripts/build_ppu15_archdsl.py
    python -B -m archsearch generate --architecture ArchDSL/ppu15.json
    python -B simulators/run.py inspect --instance architecture_instances/ppu15

输出目录已经存在时，生成器拒绝覆盖；需要使用 --output 指定另一个架构实例目录。

## 装配结构

    PPU 1.5
      HBM × 1
      LLC × 1
      CE × 10
        L2 × 1 / CE
        CU × 4 / CE，最后一个 CE 为 3 个 CU
          CUBE × 1（聚合 Tensor 能力）
          VALU × 1
          SFU × 1
          SHFL × 1
          TSM × 1
          KVD × 1
          Register × 1

总计 39 个 CU；每个 CU 的 CUBE 已包含聚合峰值，不再乘以 8 TFU。
SHFL 独立于 VALU，不把 shuffle 的工作量再次计为 TSM 搬运。
未设置专用 AIU 实例；异步描述属于负载和映射。

## 参数

所有存储带宽均为读写共享总预算，L2 另有较低写入上限。

| 组件 | 容量 | 读 / 写 / 总带宽 | 增量延迟 |
|---|---|---|---|
| HBM，全芯片 | 144 GiB | 3.2 / 3.2 / 3.2 TB/s | 300 / 1.3 GHz |
| LLC，全芯片 | 32 MiB | 2.6624 / 2.6624 / 2.6624 TB/s | 100 / 1.3 GHz |
| L2，每 CE | 1.5 MiB | 1.3312 / 0.3328 / 1.3312 TB/s | 30 / 1.3 GHz |
| KVD，每 CU | 64 KiB | 166.4 / 166.4 / 166.4 GB/s | 8 / 1.3 GHz |
| TSM，每 CU | 256 KiB | 166.4 / 166.4 / 166.4 GB/s | 30 / 1.3 GHz |

LLC→各 CE 另有 332.8 GB/s 的读返回上限；所有 CE 的两个方向共同受 `llc:fabric` 端口预算约束。
CE→LLC 的源配置 write cap=0 表示无附加 CE 写限制，不是零写带宽。
实例用 LLC 写峰值作为该链路的有限上界。
其余未单独测量的链路继承上游服务上限；源、目的存储预算同时约束请求。
这些预算不能被未来引擎逐项串行累加成多次字节传输时间。

存储 latency_seconds 是源 basic 模型声明的增量到达延迟，不包含字节服务。
普通链路额外延迟为 0，fabric 取源 fabric_latency_cycles。
本次不把存储延迟再复制到链路上。参数仍包含源配置的估计和未校准假设。

Tensor FP16 峰值为 8192 FLOP/cycle/CU × 1.3 GHz，全芯片约 415.33 TFLOP/s。
其他 Tensor 类型沿用 tile_peak 中各自的来源假设。
向量和 SFU 速率使用 element_op/s；FMA 计一个元素操作，不重复乘二。
明确 dtype 的 cost 项已迁入；通配 dtype 回退不扩展成未经验证的精度能力表。

## 当前可以做什么

- 生成并加载 PPU 微架构实例，查看端口、连线、层级及共享预算。
- 修改组件模板参数，生成独立候选实例。
- 绑定一个 Python 构造的搬运加矩阵计算测试：两个异步 load 经 HBM→LLC→L2→TSM，
  CUBE 在两个完成依赖满足后处理 128×64×96 的计算量。该用例用于装配和绑定验证。
- 检查独占计算服务需求与潜在存储路径，不能将其当作总预测耗时。

## 尚未迁入的部分

1. **寄存器与驻留**：当前来源为 512 KiB/CU，较早期 128 KiB 已更新。
   现已创建独立 Register 组件，容量 512 KiB，逻辑字长 4 B；带宽、延迟和分配粒度未建模。
   TSM/寄存器 CTA 准入与活跃范围复用尚未实现。
2. **计算数据访问**：CUBE 绑定 TSM 是 tile staging 抽象，不是物理累加器位置声明。
   VALU/SFU/SHFL 已可访问本 CU 的 Register；CUBE 也可访问 Register。
   KVD 分支仍停在 KVD，未添加未经配置的 KVD/TSM↔Register 搬运通路。
   可以绑定寄存器预驻留的计算，完整搬运与动态驻留模型仍未实现。
3. **缓存行为**：LLC 写回、L2/KVD 写穿的纯决策已描述。
   写穿策略返回 forward_write/invalidate 意图；真正的跨缓存失效、LRU、填充、
   脏数据回写与最终 drain 都需要运行时。
4. **竞争算法**：已表达共享预算和每 CE 上限，未迁入 equal-CE / equal-ready 动态仲裁。
   当前共享预算不表示已实现公平分配算法。
5. **其他操作**：wildcard dtype、执行组取整、atomic RMW 尚未迁入。
   basic 模型本来忽略的指令 tail、队列深度、warp scheduler 等不在本次引入。

这些缺口意味着实例可用于检查和修改架构，但还不是能完整替代 GTSim 的 PPU 模拟器。

寄存器属性与未知参数语义见 [Register 基本组件](register-component.md)。
