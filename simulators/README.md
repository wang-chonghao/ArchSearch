# 负载仿真入口

此目录放共用的仿真入口，不存放生成的架构实例。
通过 --instance 选择 architecture_instances/ 下的架构，再提供负载与映射。

    python -B simulators/run.py inspect --instance architecture_instances/synthetic.single_cluster
    python -B simulators/run.py plan --instance architecture_instances/synthetic.single_cluster --workload workloads/async_vector.json --mapping mappings/async_vector.json --output outputs/generated.plan.json

需要安装 archsearch 包或在项目根目录设置 PYTHONPATH=src。
目前 plan 只生成执行计划；事件仿真、运行状态和性能输出尚待实现。
