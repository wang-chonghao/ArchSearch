# 架构 DSL 与仿真器生成器

目标流程：

    ArchDSL/*.json
        → 模板展开与组件解析
        → 连接、访问关系和共享资源校验
        → architecture_instances/<架构名>/
        → ArchitectureInstance.load()
        → simulators/ 选择架构实例
        → 绑定负载与映射
        → 后续：事件仿真 / Roofline

## 目录职责

- ArchDSL/：人维护的架构装配描述。
- src/archsearch/archdsl/：DSL 展开层。
- src/archsearch/components/：共用的基础组件。
- src/archsearch/architecture/：装配后的架构数据模型和语义校验。
- src/archsearch/generator/：将 DSL 生成独立实例目录。
- architecture_instances/：每个生成的架构对应一个子目录，只有架构产物。
- simulators/：选定架构后进行负载仿真的共用入口。
- src/archsearch/architecture/instance.py：只负责加载架构实例。
- src/archsearch/simulation/runtime.py：选定架构后处理负载的共用 Simulator。
- src/archsearch/simulation/runner.py：负载仿真命令行入口。

生成目录只保存架构描述，不包含负载、映射、运行入口或执行状态。
ArchitectureInstance 是架构装配结果；Simulator 是选择该架构后处理负载的运行时。
两者分开：同一份架构实例可以供多次独立负载仿真使用。
当前 Simulator 只能生成绑定计划，时序引擎、Cache 运行状态和 Roofline 尚待实现。

## DSL

archsearch.archdsl.v1 包含：

- id：装配后架构 ID，mapping 用该 ID 绑定。
- templates：组件模板；声明 type 和属性，不声明实例 id。
- instances：实例列表，每项声明 id、template，以及可选 attributes。
- compute_access：计算实例可访问的 Buffer 端点。
- shared_bandwidth：可选的共享链路带宽池。
- description：可选说明。

两个实例可以引用同一 vector 模板，并覆盖各自参数，例如：

    {"id": "compute.vector0", "template": "vector"}
    {"id": "compute.vector1", "template": "vector",
     "attributes": {"operations": {"add.fp32": {"rate": 64000000000}}}}

两个 vector 是独立组件，模板复用不会使它们变成一个执行资源。
attributes 对字典递归覆盖，对数组及标量整体替换；不能改实例 id 或组件 type。
未覆盖属性继承模板；v1 没有删除继承字段的语法。结构不同的组件应使用不同模板。

互联仍是 type=interconnect 的组件，可从连接模板实例化，在 attributes 指定 src/dst、
带宽和 latency_seconds。共享带宽、BufferCache 两侧端点沿用基础框架语义。
现已支持 CU/CE 嵌套组模板及组端口映射；暂不支持循环或自动布线，多个实例显式列出。
端口和层级装配语义见 [组件端口与组件组](ports-and-groups.md)。
已有 archsearch.architecture.v1 平面架构文件也可以直接输入生成器。
完整可运行的 DSL 示例见 [synthetic.json](../ArchDSL/synthetic.json)。

## 生成与使用

在项目根目录 PowerShell：

    $env:PYTHONPATH = "$PWD/src"
    python -B -m archsearch generate --architecture ArchDSL/synthetic.json
    python -B simulators/run.py inspect --instance architecture_instances/synthetic.single_cluster
    python -B simulators/run.py plan --instance architecture_instances/synthetic.single_cluster --workload workloads/async_vector.json --mapping mappings/async_vector.json --output outputs/generated.plan.json

默认目标是 architecture_instances/<架构ID>/，可用 --output 指定其他架构实例目录。
已有目标不覆盖；修改 DSL 后生成另一个架构实例即可进行后续比较。

    ArchDSL/synthetic.json                  架构输入
    architecture_instances/
      synthetic.single_cluster/
        source.json                        原始 DSL 快照
        architecture.json                  展开后的架构
        manifest.json                      架构模型版本及文件哈希
        README.md                          架构实例说明
    simulators/
      run.py                               共用入口，显式选择 --instance
    outputs/                               负载绑定计划；后续存放仿真结果

生成器先展开、校验，再发布完整目录。产物不含时间戳或绝对路径，同一输入生成相同内容。
实例可移动；加载时检查文件完整性。架构更改从 DSL 重新生成，不直接修改产物。

Python API：

    from archsearch.architecture.instance import ArchitectureInstance
    from archsearch.simulation.runtime import Simulator
    from archsearch.io import read_json

    architecture = ArchitectureInstance.load("architecture_instances/synthetic.single_cluster")
    simulator = Simulator(architecture)
    plan = simulator.plan(
        read_json("workloads/async_vector.json"),
        read_json("mappings/async_vector.json"),
    )

架构状态为 assembled；负载计划状态仍为 validated_not_simulated。
当前没有输出预测时间的 run/simulate 功能，不以计划生成代替真正的性能仿真。

## C++ 生成后端

现已支持 --backend cpp，将解析后的架构生成可编译的 C++17 静态对象。
原生调用不需要 JSON、Python 或拓扑重建；详见 [C++ 架构生成](cpp-generation.md)。
