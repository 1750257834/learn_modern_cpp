# 现代 C++ 特性教程 (C++11 → C++23)

> 面向高性能计算 (HPC) 领域的系统化现代 C++ 演进指南

## 项目概述

本项目系统性地展示了 C++ 从 2011 年到 2023 年这 12 年间语言特性的演进历程。每一个特性都配有**工业级实战代码**、**底层原理剖析**和**HPC 场景下的性能考量**。

## 核心原则：Zero-Overhead

> "What you don't use, you don't pay for." — Bjarne Stroustrup

所有代码遵循以下铁律：
1. **零抽象泄漏**：每层抽象必须对应实际硬件操作
2. **内存局部性**：数据排布优先考虑 Cache Line 对齐
3. **编译期计算**：能用 constexpr 绝不动员 runtime
4. **移动优先**：拒绝不必要的拷贝，利用 RVO/NRVO

## 目录结构

```
learn_modern_cpp/
├── docs/
│   ├── 01_cpp11_overview.md      # C++11 特性概览
│   ├── 02_cpp14_overview.md      # C++14 特性概览
│   ├── 03_cpp17_overview.md      # C++17 特性概览
│   ├── 04_cpp20_overview.md      # C++20 特性概览
│   ├── 05_cpp23_overview.md      # C++23 特性概览
│   └── 06_evolution_path.md      # 特性演进路径图
├── src/
│   ├── cpp11_features.cpp        # C++11 核心特性
│   ├── cpp14_features.cpp        # C++14 增量改进
│   ├── cpp17_features.cpp        # C++17 重大更新
│   ├── cpp20_features.cpp        # C++20 范式升级
│   ├── cpp23_features.cpp        # C++23 完善补充
│   └── integrated_demo.cpp       # 综合演示
├── scripts/
│   └── build_and_run.sh          # 编译运行脚本
├── CMakeLists.txt
├── Makefile
└── README.md
```

## 快速开始

### 编译要求

- GCC 13+ (完整支持 C++23)
- Clang 17+ (完整支持 C++23)
- MSVC 2022 17.8+ (部分支持 C++23)

推荐使用 GCC 13+：

```bash
# 方式一：使用脚本
chmod +x scripts/build_and_run.sh
./scripts/build_and_run.sh

# 方式二：手动编译
g++ -std=c++23 -O3 -march=native -flto -o demo src/integrated_demo.cpp
./demo
```

### 编译选项说明

| 选项 | 作用 |
|------|------|
| `-std=c++23` | 使用 C++23 标准 |
| `-O3` | 最高优化等级 |
| `-march=native` | 针对本地 CPU 优化 |
| `-flto` | Link Time Optimization |

## 特性演进路线图

### C++11 (2011) - 现代 C++ 的基石

```
语言核心:
├── auto / decltype              ← 类型推导双雄
├── lambda 匿名函数              ← 函数式编程入门
├── constexpr                    ← 编译期计算
├── nullptr                      ← 空指针nullptr
├── range-for                    ← 范围for循环
├── override / final             ← 面向对象强化
├── default / delete             ← 特殊成员函数控制
├── noexcept                     ← 异常规范
├── noexcept(expr)               ← 编译期异常检测
├── move semantics               ← 移动语义
├── rvalue references            ← 右值引用 &&
├── initializer list             ← 初始化列表
├── alignas / alignof            ← 内存对齐
└── static_assert                ← 静态断言

标准库:
├── std::array                   ← 固定数组
├── std::tuple                  ← 元组
├── std::function                ← 函数包装器
├── std::bind                    ← 绑定器
├── std::thread                  ← 线程
├── std::mutex                   ← 互斥锁
├── std::regex                   ← 正则表达式
├── std::random                  ← 随机数
├── std::chrono                  ← 时间库
├── std::initializer_list        ← 初始化列表
├── std::begin / end             ← 迭代器free function
├── std::forward                 ← 完美转发
├── std::move                    ← 强制移动
└── emplace 系列                 ← 原位构造
```

### C++14 (2014) - 渐进式增强

```
语言特性:
├── generic lambda               ← 泛型lambda
├── constexpr 放松              ← constexpr函数扩展
├── variable templates           ← 变量模板
├── binary literals              ← 二进制字面量
├── digit separators            ← 数字分隔符
├── [[deprecated]]              ← 弃用标记
└── std::make_unique            ← make_unique

库增强:
├── std::exchange               ← 交换
├── std::quoted                 ← 字符串引用
└── std::integer_sequence       ← 整数序列
```

### C++17 (2017) - 重大更新

```
语言特性:
├── if constexpr                ← 编译期条件分支
├── inline variable             ← 内联变量
├── constexpr lambda            ← 常量lambda
├── fold expressions            ← 折叠表达式
├── nested namespace            ← 嵌套命名空间简化
├── structured bindings         ← 结构化绑定
├── deduction guides            ← 类模板参数推导
├── [[maybe_unused]]           ← 忽略未使用警告
├── [[nodiscard]]              ← 禁用忽略返回值
└── attributes on namespace/enum← 命名空间/枚举属性

标准库:
├── std::optional               ← 可选值
├── std::variant                ← 可变联合
├── std::any                    ← 任意类型
├── std::string_view            ← 字符串视图
├── std::span                   ← 连续内存视图
├── std::filesystem             ← 文件系统
├── std::apply                  ← 展开调用
├── std::invoke                ← 统一调用
├── std::clamp                  ← 限制范围
├── std::size                   ← 获取大小
├── std::data                   ← 获取数据指针
└── std::empty                  ← 判断是否为空
```

### C++20 (2020) - 范式升级

```
语言特性:
├── concepts                    ← 概念(约束模板)
├── requires                    ← requires子句
├── constrained algorithms      ← 约束算法
├── ranges                      ← 范围库
├── span-lite                   ← 轻量span
├── 3-way comparison            ← 三路比较<=> 
├── constinit                   ← 常量初始化
├── constexpr virtual          ← constexpr虚函数
├── constexpr dynamic_cast     ← constexpr RTTI
├── constexpr new/delete       ← constexpr 内存管理
├── char8_t                     ← UTF-8字符类型
├── std::format                ← 格式化库
├── std::source_location       ← 源码位置
├── std::jthread               ← 可join线程
├── coroutines                ← 协程
├── modules                    ← 模块系统
└── likely/unlikely            ← 分支预测提示
```

### C++23 (2023) - 完善与增强

```
语言特性:
├── static constexpr variable in lambdas  ← lambda静态constexpr
├── deduction guides for lambdas           ← lambda模板推导
├── constexpr std::                       ← 更多constexpr
├── explicit(bool)                        ← 条件explicit
├── char8_t as string literal             ← char8_t字符串字面量

标准库:
├── std::mdspan                           ← 多维span
├── std::expected                         ← 错误处理
├── std::print                            ← 打印函数
├── std::to_underlying                    ← 底层枚举转换
├── constexpr std::vector                 ← constexpr向量
├── constexpr std::string                 ← constexpr字符串
├── std::views::chunk_by                  ← 分块视图
├── std::views::zip_transform             ← 变换zip
├── std::ranges::to                       ← 范围转容器
├── std::out_ptr                          ← 外部指针
└── deducing this                        ← 推导this指针
```

## 性能警告标记

在代码中遇到以下标记时需特别注意：

```cpp
// ⚠️ HEAP_ALLOC: 堆内存分配 - HPC场景避免在热路径使用
// ⚠️ LOCK: 锁竞争 - 考虑无锁数据结构
// ⚠️ VIRTUAL_CALL: 虚函数调用 - 考虑devirtualization
// ✅ ZERO_OVERHEAD: 零开销替代方案存在
```

## 进阶路径建议

### 第一阶段：夯实基础 (C++11/14)
- 掌握类型推导 (auto/decltype)
- 理解移动语义和完美转发
- 熟练使用 lambda
- 理解 constexpr 能力边界

### 第二阶段：工程化 (C++17)
- 全面使用 std::optional/std::variant
- 用 std::string_view 避免字符串拷贝
- 用 std::span 处理连续内存
- 掌握结构化绑定

### 第三阶段：抽象升华 (C++20)
- 用 concepts 替代 SFINAE
- 用 ranges 表达算法意图
- 理解并应用三路比较
- 了解 coroutines 协程

### 第四阶段：极致优化 (C++23)
- 利用 constexpr std::vector/string
- 使用 std::mdspan 处理多维数据
- 掌握 std::expected 错误处理

## 参考资源

- [cppreference.com](https://en.cppreference.com) - 标准库参考
- [isocpp.org](https://isocpp.org) - ISO C++ 官方
- [cppcon.org](https://cppcon.org) - C++ 大会演讲
- [clang.llvm.org](https://clang.llvm.org/cxx_status.html) - Clang C++ 支持状态
- [gcc.gnu.org](https://gcc.gnu.org/projects/cxx-status.html) - GCC C++ 支持状态

## License

MIT License - 欢迎学习和使用

---

> "C++ is a language for writing libraries, and libraries are the real innovation." — Bjarne Stroustrup
