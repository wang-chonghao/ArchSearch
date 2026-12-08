# C++ 静态架构生成

## 使用流程

    ArchDSL → Python 生成器展开、校验并解析引用
            → architecture.hpp / architecture.cpp
            → C++17 编译为静态库
            → get_architecture() 返回已装配对象

C++ 使用阶段不加载 JSON、不运行 Python、不创建组件映射表，也不通过字符串解析连线。
生成源码中的组件、端口、连接、访问权限、共享预算和组成员均为 constexpr 静态数组；
架构对象引用这些数组。调用函数直接返回 const Architecture&，不分配堆内存。

这仍然是静态架构模型，不是已实现性能仿真的完整 C++ 模拟器。
缓存内容、队列、占用、工作负载绑定以及时序调度都属于后续每次仿真的运行状态。
名字保留为 string_view 便于显示；引用使用已解析数值索引，名字不参与运行时组图。

## 生成

在项目根目录 PowerShell：

    $env:PYTHONPATH = "$PWD/src"
    python -B -m archsearch generate --architecture ArchDSL/ppu15.json --backend cpp

默认输出 architecture_instances/ppu15_cpp；可用 --output 指定其他位置。
JSON 后端仍可使用，旧架构实例仍可加载。
生成目录已存在时不会自动覆盖。

    architecture_instances/ppu15_cpp/
      architecture.hpp    架构对象访问函数
      architecture.cpp    已装配的静态组件、端口和连接
      native_types.hpp    共用 C++ 类型定义
      CMakeLists.txt      静态库与检查程序的构建配置
      inspect.cpp        独立原生检查程序
      source.json         原始 DSL，仅用于编辑和追溯
      architecture.json   展开后配置，仅用于检查和追溯
      manifest.json       文件哈希与生成后端
      README.md           实际导出命名空间及链接目标

native_types.hpp 来自生成器自带的共用类型定义，不为某个 PPU 特例维护一套 C++ 类型。
该头文件随 Python 包一起分发，生成的 C++ 项目不依赖原项目所在位置。

## 编译和调用

支持 C++17，当前已用现有 WSL g++ 验证：

    cmake -S architecture_instances/ppu15_cpp -B build/ppu15_cpp
    cmake --build build/ppu15_cpp

生成的静态库可以链接到共用仿真器，调用方式见实例 README：
包含 architecture.hpp 后，使用其命名空间下的 get_architecture()。
命名空间和 CMake 目标采用内容哈希，允许多个不同架构候选链接到同一进程，
不会因为都叫 ppu15 而发生符号冲突。相同内容应只链接一份。

## 表达范围

- 每个计算实例及其操作速率、计量单位。
- 普通存储的容量、带宽、读写共享属性、增量延迟、缓存策略枚举。
- BufferCache 的物理总容量、两侧范围及可选共享带宽。
- 端口、组端口别名、计算访问权限、连线、共享链路池及组层级。
- 每个端口对既有物理资源的引用，避免按端口重复创造资源。

BufferCache 的容量划分尚未由负载 mapping 选定，所以两侧 storage.capacity 为 0，
并带有非 none 的 hybrid 索引；这不是零物理容量，也不是可以忽略的容量约束。
运行时必须从 Hybrid 中获取总容量和范围并验证所选分区。

缓存策略在 C++ 中是可直接分派的枚举，不需要字符串注册查询；
缓存状态机和这些策略对应的执行行为仍未实现。
容量超过 uint64、不能表示的参数或未知策略会在生成阶段失败，不截断或默默回退。

## 验证

原生测试在隔离目录中仅复制 C++ 源码和头文件；没有 JSON 或 Python 文件。
覆盖 PPU 1.5 参数/拓扑、BufferCache、独立读写带宽、嵌套组与别名、
UTF-8/特殊字符、空表、多候选共同链接，以及调用期无堆分配。

    PYTHONPATH=src python3 -B -m unittest discover -s tests -t .

Windows 没有 g++ 时原生测试会跳过；本次在 WSL 实际编译执行了原生测试。
当前校验的是架构生成和加载正确性，不是性能预测精度或仿真速度。

## 原生 API 版本 2

新增 Register 枚举、存储带宽/延迟有效标志和可选寄存器属性。未知数值的占位不能直接计费。
Storage 布局已变化，调用方和生成库都需重新编译；参见 [Register 文档](register-component.md)。
