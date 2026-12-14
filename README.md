# ArchSearch

ArchSearch 是一个面向**微架构设计与性能探索**的工具。用户可以像搭积木一样组合计算、存储和互联组件，再把同一个 tile 负载映射到不同架构上，比较执行时间、资源占用、搬运流量和瓶颈。

项目关注的是“改变组件数量、算力、容量、带宽或连接方式会怎样影响性能”。核心计算时间使用工作量 / 吞吐率，搬运时间结合实际路径带宽、延迟、缓存与竞争策略，由事件引擎根据依赖和资源约束推进。它不执行真实张量数值计算，也不是逐指令、逐周期硬件模拟器。

在线微架构编辑器：**https://wang-chonghao.github.io/ArchSearch/**。无需安装即可搭建架构并下载配置，实例生成与仿真在自己的电脑上完成。

## 当前能力

- **可组合架构**：Compute、Cache、Buffer、Memory、Register、BufferCache 与有向 Interconnect；计算组件按操作和数据类型声明吞吐率，存储/互联支持读写带宽与共享约束。
- **架构生成**：JSON ArchDSL 支持组件组、模板展开、端口与连接校验，生成独立架构实例；可导出 C++17 架构对象。C++ 后端目前生成架构，事件仿真仍由 Python 实现。
- **Python 负载 DSL**：Tensor、Region、Task/Grid、Loop、Copy、Compute、Matmul、Wait；负载使用组件类角色，通过独立映射选择实例与路径。
- **依赖与调度**：矩形区域覆盖和 RAW/WAR/WAW 自动分析，完整初始化检查；支持固定映射及多 CU 静态/动态派发。
- **性能模型**：计算与搬运事件、整对象缓存策略、静态均分/动态共享/token bucket 带宽模型。
- **结果查看**：预测时间、工作量、流量、资源占用、缓存统计，以及可独立分享的内嵌 HTML 流水图。
- **图形编辑器**：纯静态网页搭建微架构、修改参数、基础检查、草稿保存与配置下载。
- **大负载处理**：紧凑操作模板、按需事件创建与回收；汇总模式避免保存完整流水。

Roofline 评估是项目规划的一部分，**当前尚无完整的独立 Roofline 评估器**。现有资源下界不能等同于 Roofline 或经过实机校准的性能预测。

## 安装

需要 Python **3.11+**。核心运行时无第三方 Python 依赖；C++ 生成物的编译验证额外需要 CMake 和支持 C++17 的编译器。

```sh
git clone https://github.com/wang-chonghao/ArchSearch.git
cd ArchSearch
python -m venv .venv
```

激活环境：Windows PowerShell 执行 `.\.venv\Scripts\Activate.ps1`，Linux/macOS 执行 `source .venv/bin/activate`。随后安装：

```sh
python -m pip install -e .
```

也可直接使用源码：PowerShell 设置 `$env:PYTHONPATH = "$PWD/src"`，Linux/macOS 设置 `export PYTHONPATH="$PWD/src"`。

## 快速开始

### 1. 运行一个小型 tiled GEMM

```sh
python -B workloads/tiled_gemm.py
```

示例使用合成架构和 16×16 tile，默认矩阵为 32×32×32，输出预测时间及 65,536 FLOP 的工作量。参数用于功能演示，不代表某款芯片的实测数据。

### 2. 比较静态与动态多 CU 调度，并输出流水图

```sh
python -B workloads/multicu_gemm.py --output outputs/multicu_gemm
```

程序比较 1/2/4 CU 的静态与动态调度，生成汇总 JSON、各次仿真结果以及 HTML 流水图。HTML 内嵌数据与脚本，发送单个文件即可查看，不依赖外部 CDN。

### 3. 从 ArchDSL 生成实例，再运行负载

```sh
python -B -m archsearch catalog
python -B -m archsearch generate --architecture ArchDSL/synthetic.json --output outputs/quickstart-instance
python -B simulators/run.py inspect --instance outputs/quickstart-instance
python -B simulators/run.py run --instance outputs/quickstart-instance --workload workloads/async_vector.json --mapping mappings/async_vector.json --output outputs/async_vector.result.json --timeline outputs/async_vector.html
```

`generate` 负责装配架构；`plan` 只生成绑定计划；`run` 才进行时序仿真。换架构时，需要同步检查映射中的组件、路由和架构标识。

### 4. 使用在线架构编辑器

访问 https://wang-chonghao.github.io/ArchSearch/ ，无需安装 Python。编辑数据保存在浏览器，支持项目导入/导出、基础检查与架构配置下载。下载 `architecture.json` 后在本地生成实例：

```sh
python -m archsearch generate --architecture architecture.json --output architecture_instances/my_design
```

网页检查不替代生成器的完整校验；在线版暂不执行仿真。模板 ArchDSL 需先在本地展开，网页直接编辑展开后的架构。草稿不会自动同步到其他设备，请下载项目备份。

本地开发预览：

```sh
python -B scripts/build_frontend_assets.py
python -m http.server 8766 --directory frontend
```

浏览器访问 http://localhost:8766 。发布流程和边界见 [编辑器说明](docs/frontend-prototype.md)。

## 如何编写负载

负载描述操作与数据，不写死预测时间；映射选择执行实例和搬运路径。完整例子见 [tiled_gemm.py](workloads/tiled_gemm.py)。

```python
from workloads.tiled_gemm import make_workload, make_architecture, make_mapping

program = make_workload()
compiled = program.compile(make_architecture(), make_mapping())
result = compiled.run(timeline="outputs/gemm.html")
print(result["seconds"], result["work"])

# 架构批量搜索时，只保留汇总统计，减少 trace 内存。
summary = compiled.run(retain_trace=False)
```

同一 Tensor 的矩形切片可以部分重叠。编译器推导读写依赖，验证读取区域已完整初始化，并按 Tensor 声明计算容量，避免重复统计切片。分析分片不会增加计算量或搬运字节。不同 Tensor 声明仍是独立分配。

动态模式在 Task 就绪且候选 CU 资源可用时选择执行位置；静态模式由映射固定位置。当前每组重叠计算/本地存储资源同时驻留一个 Task，不模拟 ROB、抢占或 warp scheduler。

## 目录结构

```text
ArchDSL/                  # 架构 DSL 输入与示例
architectures/            # 展开架构及 PPU 参数来源
architecture_instances/   # 生成的 JSON/C++ 架构实例
frontend/                 # 本地图形编辑器
workloads/                # Python DSL 与兼容 JSON 负载
mappings/                 # 负载到组件/路由的映射
simulators/               # 选择实例后的仿真入口
src/archsearch/
  components/             # 组件类型、能力、端口
  archdsl/                # 架构 DSL 展开
  architecture/           # 架构模型、校验与实例加载
  generator/              # JSON/C++ 架构生成
  workload/               # Python DSL、区域依赖与紧凑编译
  dsl/                    # 兼容的 JSON 数据流描述
  mapping/                # 绑定和执行计划
  models/                 # Cache、带宽与 transaction 模型
  policies/               # 策略接口与兼容入口
  simulation/             # 运行时调度、事件、报告、流水图
  evaluation/             # 评估层扩展位置
scripts/                  # 校验、对照和性能基准脚本
tests/unit/               # 单元测试
tests/st/                 # CLI、C++ 生成等系统测试
docs/                     # 设计、使用方法和模型边界
outputs/                  # 本地结果，不提交到 Git
```

## 验证与性能基准

```sh
python -B -m unittest discover -s tests -t . -v
python -B scripts/benchmark_compact_workload.py --k 2048 --output outputs/compact-benchmark.json
```

C++ 系统测试需要相应编译工具。性能基准分别测量运行时间与 Python 分配峰值，并比较紧凑执行和全展开参考的完整报告；它不是硬件性能基准。完整流水仍会随实际事件数增长；紧凑执行也不是常数内存的符号解释器。

## NPU950DT_9582 示例

网页示例中可选择 NPU950DT_9582：32 AIC + 64 AIV、96 GiB GM、128 MiB L2，参数来自冻结的 TileSim 9582 配置。含 AIC/AIV 层级、局部存储与搬运通路；带宽使用明确参考点的近似，借用/外推参数及未建模项详见 [9582 迁移说明](docs/npu950dt-9582.md)。

## 模型边界与进一步阅读

PPU 1.5 示例用于迁移与架构探索，不意味着所有参数都已实机验证，来源见 [PPU 实例说明](docs/ppu15-instance.md)。Cache 当前按整对象近似命中：重叠写入会失效已有缓存与旧在途回填，但不会自动将大对象缓存转换成子区域命中。数值正确性、指令发射、bank conflict、功耗面积等不在当前模拟范围内。

- [架构设计与单位](docs/architecture-units.md)、[端口与组件组](docs/ports-and-groups.md)
- [架构生成器](docs/architecture-generator.md)、[C++ 生成](docs/cpp-generation.md)
- [Python 负载 DSL](docs/python-workload-dsl.md)、[Task 调度](docs/task-dispatch.md)
- [Cache 策略](docs/cache-models.md)、[存储带宽端口](docs/storage-bandwidth-ports.md)、[带宽策略](docs/shared-bandwidth-models.md)、[token bucket](docs/transaction-token-bucket.md)
- [图形编辑器](docs/frontend-prototype.md)、[建模契约](docs/model-contract.md)

部分早期设计文档保留阶段性记录；当前功能范围以本 README、对应模块文档及测试为准。
