# 组件端口、组件组与图形编辑器接口

## 基础端口属于组件类

每个组件类的 PORTS 定义端口名称、类别及访问方向。实例的 ports 属性产生带完整 ID、
所属组件、存储端点和资源引用的端口。端口是现有资源的视图，不增加容量、带宽或执行能力。

| 组件 | 端口 | 含义 |
|---|---|---|
| Compute | inputs、outputs | 读取操作数、写入结果，共用该计算实例 |
| Buffer / Memory / Cache | data | 访问该存储实例，允许读写 |
| BufferCache | buffer、cache | 两侧独立逻辑端点；保留可选共同带宽资源 |
| Interconnect | src、dst | 传输链路两端，不可作为存储端点使用 |

端口 ID 用冒号分隔，例如 ce0.cu0.tsm:data、ce0.cu0.vector:inputs。
点号留给组件层级，不从 vector、sfu 等命名推断硬件能力。
端口定义表示支持的访问方式；某方向带宽为零时，实际任务仍不能使用该方向。

图形编辑器可以使用同一个组件目录：

    python -B -m archsearch catalog

或者：

    from archsearch.components.models import component_catalog
    catalog = component_catalog()

目录直接读取组件类 PORTS，前端无需维护第二套端口规则。
本版目录只提供端口定义，尚未提供完整属性表单 schema 或图形前端。

## 两种连接含义

存储搬运由 Interconnect 的 src/dst 指向存储端口。
源需要可读，目的需要可写，不能连接到 Compute 端口或另一条链路的端口。
解析后保留 link_ports 中的真实端口，同时将链路 src/dst 归一到原有存储端点 ID，
因此 mapping 中的 route 仍使用 link ID，不改变原有执行计划和计费资源。

计算访问使用 compute_access，不新增一条搬运链路，例如：

    "compute_access": {
      "vector:inputs": ["tsm:data"],
      "vector:outputs": ["tsm:data"]
    }

两侧可以访问不同的 Buffer；负载绑定时分别检查读取和写入权限。
未声明的一侧没有访问权限。每个计算实例至少要有一个访问声明。
为兼容旧配置，使用计算实例 ID 作为键仍同时声明输入与输出权限。

普通存储的旧端点 ID、BufferCache 的原有 .buffer / .cache 端点仍有效。
端口语法和旧语法最终引用相同的存储资源，不能通过别名获得额外带宽。

## 组件组

ArchDSL 的 templates 可定义 type=group。组包含：

- instances：子组件或子组实例。
- ports：对外端口名到内部端口的映射。
- compute_access：组内计算访问关系。
- shared_bandwidth：可选的组内共享链路带宽预算。

例如 CU 模板：

    "CU": {
      "type": "group",
      "instances": [
        {"id": "vector", "template": "vector"},
        {"id": "tsm", "template": "tsm"}
      ],
      "ports": {
        "tsm": "tsm:data",
        "inputs": "vector:inputs",
        "outputs": "vector:outputs"
      },
      "compute_access": {
        "vector:inputs": ["tsm:data"],
        "vector:outputs": ["tsm:data"]
      }
    }

组内引用都相对于当前组；外部通过组端口连接。组端口也可继续指向子组端口，
比如 CE 的 cu0_tsm 指向 cu0:tsm，最终指向 ce0.cu0.tsm:data。
别名解析后仍只有一个物理资源，不增加额外延迟或吞吐。

多个实例引用同一个组模板会分别展开资源。若需要共享 L2，应在 CE 内放一个 L2，
然后把多个 CU 接到它，而不是把 L2 放入 CU 模板后复制。
模板支持嵌套，递归引用被拒绝。当前仍显式列出多个实例，未增加 count 或循环语法。

组不是封闭访问权限边界；展开后的完整端口路径也可用于连接。
组端口只允许映射到本组内部的真实组件，不能把外部资源冒充内部成员。
展开结果中的 groups 保留父子关系及直接成员；port_aliases 保留组端口映射。
图形布局、颜色等编辑器状态尚未实现，不进入性能模型。

## 可运行示例

[双 CE 示例](../ArchDSL/two_ce.json) 包含两个 CE，每个 CE 有两个 CU 和一个共享 L2。
每个 CU 有 vector 和 TSM；两个 CE 共同连接一份 Memory。
数值均为合成参数，不代表实际 PPU 参数。

    $env:PYTHONPATH = "$PWD/src"
    python -B -m archsearch generate --architecture ArchDSL/two_ce.json
    python -B simulators/run.py inspect --instance architecture_instances/synthetic.two_ce

生成产物留在 architecture_instances/；simulators/ 继续只负责选定架构后的负载处理。
inspect 输出 ports、link_ports、compute_port_access、groups 和 port_aliases，
可供后续前端直接展示展开后的组件、连线及共享资源。

## Register 基本组件

已增加独立 Register 类型：容量必填，逻辑字长、分配粒度、带宽与延迟可选；未知值不当作零。
组件目录提供 register:data 读写端口。详见 [Register 属性与语义](register-component.md)。
