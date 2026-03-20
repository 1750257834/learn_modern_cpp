/**
 * =============================================================================
 * C++11 现代特性全面教程
 * =============================================================================
 * 
 * 本文件系统展示 C++11 引入的所有核心特性
 * 每一个特性都配有详细的中文注释和 HPC 性能考量
 * 
 * C++11 (2011) - 现代 C++ 的基石
 * 这是 C++ 历史上最重要的标准之一，引入大量现代化特性
 * 
 * =============================================================================
 */

#define _CRT_SECURE_NO_WARNINGS  // 禁用 MSVC 安全警告

#include <iostream>
#include <vector>
#include <string>
#include <memory>
#include <functional>
#include <thread>
#include <mutex>
#include <chrono>
#include <array>
#include <tuple>
#include <initializer_list>
#include <regex>
#include <random>
#include <type_traits>
#include <atomic>
#include <condition_variable>
#include <queue>
#include <map>
#include <set>
#include <list>
#include <forward_list>
#include <deque>
#include <algorithm>
#include <numeric>
#include <iterator>
#include <cstdint>
#include <limits>
#include <cassert>
#include <sstream>
#include <fstream>
#include <streambuf>
#include <codecvt>
#include <locale>

// ============================================================================
// 章节 1: 类型推导 (Type Deduction)
// ============================================================================
// 宏观设计: 就像机械制造中的"通用接口"——不再需要为每个尺寸的螺丝
//          设计专门的扳手，而是一把可调节扳手适应所有规格
// 微观底层: auto 使用 TAD (Template Argument Deduction) 机制，
//          编译器在编译期通过上下文推导类型，无运行时开销
// ============================================================================

namespace chapter_type_deduction {
    
    // ----------------------------------------------------------------------------
    // 1.1 auto 关键字 - 自动类型推导
    // ----------------------------------------------------------------------------
    // 工业比喻: 就像智能机器人根据放入的零件自动识别尺寸
    // 底层原理: 编译器在编译期完成类型推导，无运行时开销
    // HPC 考量: auto 不会影响性能，编译后类型完全确定
    
    void demo_auto() {
        std::cout << "\n=== 1.1 auto 关键字 ===" << std::endl;
        
        // 基础类型推导
        auto a = 42;                    // int
        auto b = 3.14;                  // double
        auto c = "hello";              // const char*
        auto d = std::vector<int>{1, 2, 3};  // std::vector<int>
        
        std::cout << "a = " << a << ", type: int" << std::endl;
        std::cout << "b = " << b << ", type: double" << std::endl;
        std::cout << "c = " << c << ", type: const char*" << std::endl;
        
        // 复杂类型推导 - 避免冗长的迭代器声明
        std::map<std::string, std::vector<double>> data;
        data["key"] = {1.1, 2.2, 3.3};
        
        // C++11 之前: std::map<std::string, std::vector<double>>::iterator
        // C++11 之后: auto
        for (auto it = data.begin(); it != data.end(); ++it) {
            std::cout << it->first << ": ";
            for (auto val : it->second) {
                std::cout << val << " ";
            }
            std::cout << std::endl;
        }
        
        // 注意: auto 会丢弃 cv 限定符 (const, volatile)
        const int x = 10;
        auto y = x;  // y 是 int，不是 const int！如果需要保留，用 const auto&
        
        // 正确保留 const
        const auto& z = x;  // z 是 const int&
    }
    
    // ----------------------------------------------------------------------------
    // 1.2 decltype 关键字 - 编译期类型查询
    // ----------------------------------------------------------------------------
    // 工业比喻: 就像质量检测仪——只检测类型，不改变任何东西
    // 底层原理: decltype 是纯编译期操作，返回表达式的类型，不执行表达式
    // HPC 考量: 零运行时开销，用于模板元编程和类型萃取
    
    void demo_decltype() {
        std::cout << "\n=== 1.2 decltype 关键字 ===" << std::endl;
        
        int x = 5;
        int& rx = x;
        int* px = &x;
        
        // decltype 推导规则
        decltype(x) a = 10;      // a 是 int
        decltype(rx) b = a;      // b 是 int& (引用折叠)
        decltype(px) c = &a;     // c 是 int*
        decltype(x + 3) d = 7;   // d 是 int (prvalue)
        decltype((x)) e = x;    // e 是 int& (加括号变 lvalue)
        
        std::cout << "decltype(x):   int" << std::endl;
        std::cout << "decltype(rx):  int&" << std::endl;
        std::cout << "decltype(px):  int*" << std::endl;
        std::cout << "decltype(x+3): int" << std::endl;
        std::cout << "decltype((x)): int& (括号使表达式成为左值)" << std::endl;
        
        // 实际应用: 类型萃取
        std::vector<int> vec = {1, 2, 3};
        using VecType = decltype(vec);  // 获取 vec 的类型
        
        // decltype 在尾返回类型中的经典用法
        auto add(int a, int b) -> decltype(a + b) {
            return a + b;
        }
    }
    
    // ----------------------------------------------------------------------------
    // 1.3 auto + decltype 组合: 尾返回类型 (Trailing Return Type)
    // ----------------------------------------------------------------------------
    // 工业比喻: 就像在装配线末端安装最终检测设备
    // 底层原理: 解决前置返回类型无法引用参数名的问题
    
    template<typename T, typename U>
    auto multiply(T a, U b) -> decltype(a * b) {
        return a * b;
    }
    
    // C++14 泛型 lambda 可以简化为:
    // auto multiply = [](auto a, auto b) { return a * b; };
    
    void demo_trailing_return() {
        std::cout << "\n=== 1.3 尾返回类型 ===" << std::endl;
        
        auto result = multiply(3, 4.5);  // double: 13.5
        std::cout << "multiply(3, 4.5) = " << result << std::endl;
        
        auto result2 = multiply(2, 3);  // int: 6
        std::cout << "multiply(2, 3) = " << result2 << std::endl;
    }
}

// ============================================================================
// 章节 2: Lambda 匿名函数
// ============================================================================
// 宏观设计: 就像制造业中的"临时工"——需要时立即召来工作，
//          完成后立即解散，无需正式编制（命名函数）
// 底层原理: Lambda 是函数对象(仿函数)的语法糖，编译时生成匿名类
//          捕获列表对应类的成员变量，实现闭包功能
// HPC 考量: 避免不必要的函数指针调用，建议使用 inline 展开
// ============================================================================

namespace chapter_lambda {
    
    void demo_basic_lambda() {
        std::cout << "\n=== 2.1 基础 Lambda ===" << std::endl;
        
        // 最简 lambda: [] 不捕获任何变量
        auto hello = []() { std::cout << "Hello, Lambda!" << std::endl; };
        hello();  // 调用 lambda
        
        // 带参数的 lambda
        auto add = [](int a, int b) { return a + b; };
        std::cout << "add(3, 4) = " << add(3, 4) << std::endl;
        
        // 带返回类型声明
        auto divide = [](double a, double b) -> double {
            return b != 0 ? a / b : 0.0;
        };
        std::cout << "divide(10, 3) = " << divide(10, 3) << std::endl;
        
        // 泛型 lambda (C++14) - 自动参数类型推导
        // auto print = [](auto x) { std::cout << x << std::endl; };
    }
    
    void demo_capture_list() {
        std::cout << "\n=== 2.2 捕获列表 ===" << std::endl;
        
        int x = 10;
        int y = 20;
        
        // [=] 按值捕获所有外部变量 (拷贝一份)
        auto capture_by_value = [=]() { 
            std::cout << "capture by value: x = " << x << ", y = " << y << std::endl;
        };
        capture_by_value();
        
        // [&] 按引用捕获所有外部变量 (直接使用原变量)
        auto capture_by_reference = [&]() { 
            x = 100;  // 修改外部变量
            std::cout << "capture by reference: x = " << x << std::endl;
        };
        capture_by_reference();
        std::cout << "after lambda, x = " << x << std::endl;
        
        // [x] 按值捕获 x
        // [&x] 按引用捕获 x
        // [=, &x] 除 x 按引用外，其他按值捕获
        // [&, x] 除 x 按值外，其他按引用捕获
        
        // C++14+: 初始化捕获 (移动捕获)
        auto vec = std::vector<int>{1, 2, 3};
        auto moved_lambda = [v = std::move(vec)]() { 
            std::cout << "moved vector size: " << v.size() << std::endl;
        };
        moved_lambda();
        
        // this 指针捕获 (类成员 lambda)
        // [this] 捕获 this 指针
        // [*this] 拷贝捕获 (C++17)
    }
    
    void demo_lambda_as_callback() {
        std::cout << "\n=== 2.3 Lambda 作为回调 ===" << std::endl;
        
        std::vector<int> vec = {5, 2, 8, 1, 9, 3};
        
        // 使用 std::sort + lambda
        std::sort(vec.begin(), vec.end(), [](int a, int b) {
            return a > b;  // 降序排列
        });
        
        std::cout << "Sorted (desc): ";
        for (int v : vec) std::cout << v << " ";
        std::cout << std::endl;
        
        // 使用 std::find_if + lambda
        auto it = std::find_if(vec.begin(), vec.end(), [](int x) {
            return x > 5;
        });
        if (it != vec.end()) {
            std::cout << "First element > 5: " << *it << std::endl;
        }
        
        // 使用 std::count_if
        int count = std::count_if(vec.begin(), vec.end(), [](int x) {
            return x > 5;
        });
        std::cout << "Count of elements > 5: " << count << std::endl;
    }
    
    void demo_lambda_with_std_function() {
        std::cout << "\n=== 2.4 std::function 包装 Lambda ===" << std::endl;
        
        // std::function: 可存储任何可调用对象
        // ⚠️ 注意: std::function 有额外的堆内存分配和虚函数调用开销
        //         HPC 场景应避免在热路径中使用
        
        std::function<int(int, int)> callback;
        
        callback = [](int a, int b) { return a * b; };
        std::cout << "callback(3, 4) = " << callback(3, 4) << std::endl;
        
        callback = [](int a, int b) { return a + b; };
        std::cout << "callback(3, 4) = " << callback(3, 4) << std::endl;
        
        // ✅ HPC 推荐: 使用模板参数直接调用，避免 std::function 开销
        auto direct_call = [](int a, int b) { return a - b; };
        std::cout << "direct_call(10, 3) = " << direct_call(10, 3) << std::endl;
    }
    
    // 高级: Lambda 的类型萃取
    void demo_lambda_traits() {
        std::cout << "\n=== 2.5 Lambda 类型萃取 ===" << std::endl;
        
        auto lambda = [](int a, int b) { return a + b; };
        
        // C++14 decltype 可以获取 lambda 类型
        using LambdaType = decltype(lambda);
        
        // Lambda 本质是匿名类，重载了 operator()
        // 每个 lambda 都有唯一类型，即使是相同签名
        auto lambda2 = [](int a, int b) { return a + b; };
        // lambda 和 lambda2 是不同类型！
        
        std::cout << "Lambda is stateless: " << std::is_empty<LambdaType>::value << std::endl;
    }
}

// ============================================================================
// 章节 3: constexpr - 编译期计算
// ============================================================================
// 宏观设计: 就像"预制工厂"——在建造前就做好所有能做的准备工作
//          真正施工时只需组装，减少现场施工时间
// 底层原理: constexpr 函数要求编译期可求值，编译器会尝试在编译时计算
//          如果无法编译期计算，会回退到运行时
// HPC 考量: 编译期计算 = 零运行时开销，是 HPC 优化的终极武器
// ============================================================================

namespace chapter_constexpr {
    
    // ----------------------------------------------------------------------------
    // 3.1 constexpr 函数 - 编译期计算
    // ----------------------------------------------------------------------------
    
    // C++11: constexpr 函数只能有一条 return 语句
    constexpr int square(int x) {
        return x * x;
    }
    
    // C++14+: constexpr 函数可以包含多条语句
    constexpr int factorial(int n) {
        if (n <= 1) return 1;
        return n * factorial(n - 1);
    }
    
    // C++17+: constexpr lambda (见 cpp17_features.cpp)
    
    void demo_constexpr_function() {
        std::cout << "\n=== 3.1 constexpr 函数 ===" << std::endl;
        
        // 编译期计算
        constexpr int result = square(5);  // 编译器计算: 25
        std::cout << "constexpr square(5) = " << result << std::endl;
        static_assert(result == 25, "compile-time calculation");  // 编译时断言
        
        // 运行时计算 (当参数不是编译期常量时)
        int runtime_val = 10;
        int runtime_result = square(runtime_val);  // 运行时计算
        std::cout << "runtime square(10) = " << runtime_result << std::endl;
        
        // 递归计算阶乘
        constexpr int fact5 = factorial(5);  // 120
        std::cout << "constexpr factorial(5) = " << fact5 << std::endl;
        static_assert(fact5 == 120, "factorial compile-time");
    }
    
    // ----------------------------------------------------------------------------
    // 3.2 constexpr 变量 - 编译期常量
    // ----------------------------------------------------------------------------
    
    void demo_constexpr_variable() {
        std::cout << "\n=== 3.2 constexpr 变量 ===" << std::endl;
        
        // constexpr 变量必须是编译期常量
        constexpr double PI = 3.141592653589793;
        constexpr int MAX_SIZE = 100;
        constexpr auto MSG = "Hello";  // const char*
        
        std::cout << "PI = " << PI << std::endl;
        std::cout << "MAX_SIZE = " << MAX_SIZE << std::endl;
        
        // constexpr vs const:
        // - const: 运行时常量，值在初始化后不变
        // - constexpr: 编译期常量，值必须在编译时确定
    }
    
    // ----------------------------------------------------------------------------
    // 3.3 constexpr 类和构造函数
    // ----------------------------------------------------------------------------
    
    class Point {
    public:
        int x, y;
        
        // constexpr 构造函数
        constexpr Point(int x = 0, int y = 0) : x(x), y(y) {}
        
        // constexpr 成员函数
        constexpr int getX() const { return x; }
        constexpr int getY() const { return y; }
        
        // C++20: constexpr 虚函数
        // constexpr int distance() const { return x * x + y * y; }
    };
    
    void demo_constexpr_class() {
        std::cout << "\n=== 3.3 constexpr 类 ===" << std::endl;
        
        constexpr Point p1(3, 4);  // 编译期构造
        constexpr Point p2(1, 2);
        
        static_assert(p1.getX() == 3, "constexpr member function");
        
        std::cout << "Point(3, 4): x=" << p1.getX() << ", y=" << p1.getY() << std::endl;
        
        // constexpr 数组大小
        int arr[square(3)] = {};  // 编译期确定数组大小
        std::cout << "Array size: " << sizeof(arr) / sizeof(arr[0]) << std::endl;
    }
    
    // ----------------------------------------------------------------------------
    // 3.4 static_assert - 编译期静态断言
    // ----------------------------------------------------------------------------
    
    void demo_static_assert() {
        std::cout << "\n=== 3.4 static_assert ===" << std::endl;
        
        // static_assert(条件, 消息) - 编译期断言
        static_assert(sizeof(int) >= 4, "int must be at least 32 bits");
        static_assert(sizeof(void*) >= 4, "pointer must be at least 32 bits");
        
        // 编译期类型检查
        static_assert(std::is_integral<int>::value, "int must be integral");
        static_assert(std::is_trivially_destructible<Point>::value, "Point is trivially destructible");
        
        std::cout << "All static_asserts passed!" << std::endl;
    }
}

// ============================================================================
// 章节 4: 智能指针 (Smart Pointers)
// ============================================================================
// 宏观设计: 就像"自动化的仓库管理系统"——不再需要手动记录和释放资源
//          系统自动跟踪对象生命周期，自动归还内存
// 底层原理: RAII (Resource Acquisition Is Initialization) 模式
//          构造函数获取资源，析构函数释放资源
// HPC 考量: 避免内存泄漏，但在 HPC 场景优先使用栈对象和静态分配
// ============================================================================

namespace chapter_smart_pointers {
    
    // 演示类 - 模拟资源
    class Resource {
    public:
        int id;
        Resource(int i) : id(i) {
            std::cout << "Resource " << id << " acquired" << std::endl;
        }
        ~Resource() {
            std::cout << "Resource " << id << " released" << std::endl;
        }
        void process() { std::cout << "Processing resource " << id << std::endl; }
    };
    
    // ----------------------------------------------------------------------------
    // 4.1 std::unique_ptr - 独占所有权的智能指针
    // ----------------------------------------------------------------------------
    // 工业比喻: 就像唯一一把钥匙——只能一个人持有，独占资源
    // 底层原理: 禁用拷贝构造函数和拷贝赋值运算符，确保独占
    //          移动语义实现所有权转移
    // HPC 考量: 零开销封装 (zero-cost abstraction)，性能接近裸指针
    
    void demo_unique_ptr() {
        std::cout << "\n=== 4.1 std::unique_ptr ===" << std::endl;
        
        // 创建 unique_ptr
        auto ptr1 = std::make_unique<Resource>(1);
        ptr1->process();
        
        // ⚠️ 注意: C++11 没有 make_unique，C++14 添加
        // C++11: std::unique_ptr<Resource>(new Resource(1))
        
        // 移动所有权
        auto ptr2 = std::move(ptr1);  // ptr1 变为空，ptr2 获得所有权
        if (!ptr1) std::cout << "ptr1 is now empty" << std::endl;
        if (ptr2) ptr2->process();
        
        // 释放资源
        ptr2.reset();  // 先释放，再置空
        if (!ptr2) std::cout << "ptr2 is now empty" << std::endl;
        
        // unique_ptr 作为数组
        auto arr = std::make_unique<int[]>(10);
        arr[0] = 42;
        std::cout << "arr[0] = " << arr[0] << std::endl;
    }
    
    // ----------------------------------------------------------------------------
    // 4.2 std::shared_ptr - 共享所有权的智能指针
    // ----------------------------------------------------------------------------
    // 工业比喻: 就像"共享单车系统"——多个人可以共用，但有计数器记录
    // 底层原理: 引用计数，需要额外的原子操作维护计数，有一定开销
    // HPC 考量: ⚠️ 引用计数有原子操作开销，避免循环引用
    //          考虑使用 std::enable_shared_from_this 或 weak_ptr
    
    void demo_shared_ptr() {
        std::cout << "\n=== 4.2 std::shared_ptr ===" << std::endl;
        
        auto ptr1 = std::make_shared<Resource>(2);
        std::cout << "Use count: " << ptr1.use_count() << std::endl;
        
        {
            auto ptr2 = ptr1;  // 拷贝，引用计数 +1
            std::cout << "Use count after copy: " << ptr1.use_count() << std::endl;
            ptr2->process();
        }  // ptr2 销毁，引用计数 -1
        
        std::cout << "Use count after scope: " << ptr1.use_count() << std::endl;
        
        // weak_ptr - 不增加引用计数的"观察者"
        std::weak_ptr<Resource> weak = ptr1;
        std::cout << "Weak count: " << weak.use_count() << std::endl;
        
        if (auto sp = weak.lock()) {  // 尝试获取 shared_ptr
            sp->process();
        }
    }
    
    // ----------------------------------------------------------------------------
    // 4.3 自定义删除器
    // ----------------------------------------------------------------------------
    
    void demo_custom_deleter() {
        std::cout << "\n=== 4.3 自定义删除器 ===" << std::endl;
        
        // unique_ptr 自定义删除器
        auto deleter = [](Resource* r) {
            std::cout << "Custom deletion of Resource " << r->id << std::endl;
            delete r;
        };
        
        std::unique_ptr<Resource, decltype(deleter)> ptr(
            new Resource(3), deleter
        );
        
        // shared_ptr 自定义删除器
        auto shared_deleter = [](Resource* r) {
            std::cout << "Custom shared deletion of Resource " << r->id << std::endl;
            delete r;
        };
        
        auto sptr = std::shared_ptr<Resource>(
            new Resource(4), shared_deleter
        );
    }
}

// ============================================================================
// 章节 5: 移动语义 (Move Semantics)
// ============================================================================
// 宏观设计: 就像"工厂流水线上的物料搬运"——不再每次都复制整个产品
//          而是直接把产品从一个工位"移交"到另一个工位
// 底层原理: 右值引用 (T&&) 绑定到临时对象/即将销毁的对象
//          移动构造函数和移动赋值运算符实现所有权转移
// HPC 考量: 避免不必要的拷贝，极大提升性能
// ============================================================================

namespace chapter_move_semantics {
    
    // 演示类 - 大型数据容器
    class BigBuffer {
    public:
        size_t size;
        int* data;
        
        // 构造函数
        BigBuffer(size_t s) : size(s), data(new int[s]) {
            std::cout << "BigBuffer constructed with size " << size << std::endl;
        }
        
        // 拷贝构造函数 (深拷贝)
        BigBuffer(const BigBuffer& other) : size(other.size), data(new int[other.size]) {
            std::cout << "BigBuffer copied (size " << size << ")" << std::endl;
            std::copy(other.data, other.data + other.size, data);
        }
        
        // 移动构造函数 (转移所有权)
        BigBuffer(BigBuffer&& other) noexcept : size(other.size), data(other.data) {
            std::cout << "BigBuffer moved (size " << size << ")" << std::endl;
            other.size = 0;
            other.data = nullptr;
        }
        
        // 拷贝赋值
        BigBuffer& operator=(const BigBuffer& other) {
            std::cout << "BigBuffer copy assigned" << std::endl;
            if (this != &other) {
                delete[] data;
                size = other.size;
                data = new int[other.size];
                std::copy(other.data, other.data + other.size, data);
            }
            return *this;
        }
        
        // 移动赋值
        BigBuffer& operator=(BigBuffer&& other) noexcept {
            std::cout << "BigBuffer move assigned" << std::endl;
            if (this != &other) {
                delete[] data;
                size = other.size;
                data = other.data;
                other.size = 0;
                other.data = nullptr;
            }
            return *this;
        }
        
        ~BigBuffer() {
            delete[] data;
            std::cout << "BigBuffer destroyed" << std::endl;
        }
    };
    
    void demo_move_semantics() {
        std::cout << "\n=== 5.1 移动语义 ===" << std::endl;
        
        // 创建临时对象，然后移动
        BigBuffer create_buffer() {
            return BigBuffer(1000);  // NRVO 可能触发，不移动
        }
        
        // 强制移动
        BigBuffer buffer(100);
        BigBuffer buffer2 = std::move(buffer);  // 移动构造
        
        // std::move 不会移动任何东西！只是将左值转为右值引用
        // ⚠️ 警告: std::move 后原对象不应再使用
    }
    
    // ----------------------------------------------------------------------------
    // 5.2 std::move 的底层原理
    // ----------------------------------------------------------------------------
    
    void demo_move_implementation() {
        std::cout << "\n=== 5.2 std::move 原理 ===" << std::endl;
        
        // std::move 本质上只是一个类型转换
        // template<typename T>
        // constexpr std::remove_reference_t<T>&& move(T&& x) noexcept {
        //     return static_cast<std::remove_reference_t<T>&&>(x);
        // }
        
        int x = 10;
        auto moved = std::move(x);  // static_cast<int&&>(x)
        // 注意: int 是 POD 类型，移动和拷贝效果相同
        
        std::cout << "After std::move, x is in valid but unspecified state" << std::endl;
    }
    
    // ----------------------------------------------------------------------------
    // 5.3 完美转发 (Perfect Forwarding)
    // ----------------------------------------------------------------------------
    // 工业比喻: 就像"传送带"——原封不动地把物料传递给下一个工位
    //          不做任何修改，保持原始属性（左值/右值）
    // 底层原理: 使用 std::forward<T> 保持参数的 value category
    
    template<typename Func, typename Arg>
    void wrapper(Func&& func, Arg&& arg) {
        // std::forward 保持 arg 的原始类型属性
        func(std::forward<Arg>(arg));
    }
    
    void demo_perfect_forwarding() {
        std::cout << "\n=== 5.3 完美转发 ===" << std::endl;
        
        auto print = [](int& x) { std::cout << "lvalue" << std::endl; };
        auto print_r = [](int&& x) { std::cout << "rvalue" << std::endl; };
        
        int a = 5;
        wrapper(print, a);      // 传递左值
        wrapper(print_r, 10);    // 传递右值
    }
    
    // ----------------------------------------------------------------------------
    // 5.4 std::forward 原理
    // ----------------------------------------------------------------------------
    
    template<typename T>
    T&& forward(std::remove_reference_t<T>& arg) {
        // 如果 T 是 int&，返回 int&
        // 如果 T 是 int&&，返回 int&&
        return static_cast<T&&>(arg);
    }
    
    void demo_forward_principle() {
        std::cout << "\n=== 5.4 std::forward 原理 ===" << std::endl;
        
        // forward 保持 value category
        // 左值引用 -> 左值引用
        // 右值引用 -> 右值引用
    }
}

// ============================================================================
// 章节 6: 初始化列表 (Initializer List)
// ============================================================================
// 宏观设计: 就像"标准化配料表"——无论什么容器，都可以用统一格式添加元素
// 底层原理: std::initializer_list 是编译器生成的轻量对象
//          在栈上存储元素的 begin/end 指针
// HPC 考量: 避免多次分配，直接使用初始化列表构造
// ============================================================================

namespace chapter_initializer_list {
    
    // 自定义类支持初始化列表
    class Widget {
    public:
        std::vector<int> data;
        
        // 构造函数接受 initializer_list
        Widget(std::initializer_list<int> init) : data(init) {
            std::cout << "Widget initialized with " << data.size() << " elements" << std::endl;
        }
    };
    
    void demo_initializer_list() {
        std::cout << "\n=== 6.1 初始化列表 ===" << std::endl;
        
        // std::vector 初始化
        std::vector<int> v1 = {1, 2, 3, 4, 5};
        std::vector<int> v2{1, 2, 3, 4, 5};  // 等价
        
        // std::map 初始化
        std::map<std::string, int> m = {
            {"apple", 1},
            {"banana", 2},
            {"orange", 3}
        };
        
        // 自定义类初始化
        Widget w = {1, 2, 3, 4, 5};
        
        // 数组初始化
        int arr[] = {1, 2, 3, 4, 5};
        
        // std::array 初始化 (C++11)
        std::array<int, 5> arr2 = {1, 2, 3, 4, 5};
        
        for (int x : v1) std::cout << x << " ";
        std::cout << std::endl;
    }
    
    // ----------------------------------------------------------------------------
    // 6.2 std::array - 固定大小的栈数组
    // ----------------------------------------------------------------------------
    // 相比 C 风格数组的优势:
    // 1. 没有退化为指针的问题
    // 2. 支持 STL 算法
    // 3. 拥有 .size() 方法
    // 4. 不会有缓冲区溢出
    
    void demo_std_array() {
        std::cout << "\n=== 6.2 std::array ===" << std::endl;
        
        std::array<int, 5> arr = {1, 2, 3, 4, 5};
        
        // 不退化为指针！
        std::cout << "Size: " << arr.size() << std::endl;
        
        // 支持 STL 算法
        std::sort(arr.begin(), arr.end(), std::greater<int>());
        
        // 范围 for
        for (int x : arr) std::cout << x << " ";
        std::cout << std::endl;
        
        // ⚠️ 注意: std::array<T, N> 如果 T 是非平凡类型
        //         初始化 N 个元素会有 N 次构造开销
    }
}

// ============================================================================
// 章节 7: nullptr - 空指针
// ============================================================================
// 宏观设计: 就像"统一的占位符"——不再用 0 和 NULL 混淆
// 底层原理: nullptr 是 std::nullptr_t 类型的唯一实例
//          解决 NULL 在重载中的二义性问题
// HPC 考量: 无性能差异，提高代码可读性和安全性
// ============================================================================

namespace chapter_nullptr {
    
    void func(int i) {
        std::cout << "func(int): " << i << std::endl;
    }
    
    void func(int* p) {
        std::cout << "func(int*): " << (p ? *p : -1) << std::endl;
    }
    
    void demo_nullptr() {
        std::cout << "\n=== 7.1 nullptr ===" << std::endl;
        
        // NULL 在 C++ 中是 0，是 int 类型
        // 导致重载决议时选择 int 版本
        func(NULL);   // 调用 func(int) - 不符合预期！
        func(nullptr); // 调用 func(int*) - 正确
        
        // nullptr 可以转换为任何指针类型
        int* p = nullptr;
        double* dp = nullptr;
        void* vp = nullptr;
        
        // nullptr 可以用于 bool 上下文
        if (p == nullptr) {
            std::cout << "p is null" << std::endl;
        }
        
        // nullptr_t 类型
        std::nullptr_t np = nullptr;
        (void)np;  // 抑制未使用警告
    }
}

// ============================================================================
// 章节 8: 范围 for 循环 (Range-based for)
// ============================================================================
// 宏观设计: 就像"自动装配线"——告诉机器要处理什么，而不是怎么逐个处理
// 底层原理: 编译器自动生成迭代器代码
// HPC 考量: 范围 for 不会引入额外开销，与手写迭代器等价
// ============================================================================

namespace chapter_range_for {
    
    void demo_range_for() {
        std::cout << "\n=== 8.1 范围 for 循环 ===" << std::endl;
        
        std::vector<int> vec = {1, 2, 3, 4, 5};
        
        // 基本范围 for
        for (int x : vec) {
            std::cout << x << " ";
        }
        std::cout << std::endl;
        
        // 范围 for + 引用 (可修改元素)
        for (int& x : vec) {
            x *= 2;
        }
        std::cout << "After doubling: ";
        for (int x : vec) {
            std::cout << x << " ";
        }
        std::cout << std::endl;
        
        // const 引用 (避免拷贝)
        for (const int& x : vec) {
            std::cout << x << " ";
        }
        std::cout << std::endl;
        
        // C++20: init-statement + range-for
        // for (auto&& vec2 = get_vector(); auto& x : vec2) { ... }
        
        // C++20: 允许使用 ; 替代 :
        // for (auto x : vec);  // 空循环，常用于 dispose 模式
    }
}

// ============================================================================
// 章节 9: override 和 final
// ============================================================================
// 宏观设计: 就像"质量检验标签"——明确标记函数的性质，防止意外修改
// 底层原理: 编译器在编译期检查声明与基类是否匹配
// HPC 考量: 零运行时开销，编译期检查
// ============================================================================

namespace chapter_override_final {
    
    class Base {
    public:
        virtual void foo() const { std::cout << "Base::foo()" << std::endl; }
        virtual void bar() { std::cout << "Base::bar()" << std::endl; }
        virtual ~Base() = default;
    };
    
    class Derived : public Base {
    public:
        // override: 明确表示覆盖基类虚函数
        // 如果基类没有对应虚函数，编译报错
        void foo() const override { std::cout << "Derived::foo()" << std::endl; }
        
        // 忘记 const 导致编译错误
        // void bar() override { std::cout << "Derived::bar()" << std::endl; }  // Error!
        
        // final: 禁止进一步覆盖
        void bar() final { std::cout << "Derived::bar()" << std::endl; }
    };
    
    class FinalClass final {
    public:
        // class cannot be derived from
    };
    
    // class Broken : public FinalClass {};  // Error!
    
    void demo_override_final() {
        std::cout << "\n=== 9.1 override 和 final ===" << std::endl;
        
        Base* b = new Derived();
        b->foo();  // Derived::foo()
        b->bar();  // Derived::bar()
        delete b;
    }
}

// ============================================================================
// 章节 10: default 和 delete
// ============================================================================
// 宏观设计: 就像"标准化/定制化开关"——告诉编译器使用默认实现还是禁止操作
// 底层原理: 使用 delete 可以在编译期完全禁止某些函数调用
// HPC 考量: default 生成的特殊成员函数经过优化，往往比手动实现更高效
// ============================================================================

namespace chapter_default_delete {
    
    class NonCopyable {
    public:
        NonCopyable() = default;
        
        // 禁止拷贝
        NonCopyable(const NonCopyable&) = delete;
        NonCopyable& operator=(const NonCopyable&) = delete;
        
        // 仍然可以移动
        NonCopyable(NonCopyable&&) = default;
        NonCopyable& operator=(NonCopyable&&) = default;
    };
    
    class OnlyMovable {
    public:
        OnlyMovable() = default;
        OnlyMovable(OnlyMovable&&) = default;
        OnlyMovable& operator=(OnlyMovable&&) = default;
        
        // 禁止拷贝
        OnlyMovable(const OnlyMovable&) = delete;
        OnlyMovable& operator=(const OnlyMovable&) = delete;
    };
    
    class ExplicitConstructor {
    public:
        // 禁止隐式转换
        explicit ExplicitConstructor(int) { std::cout << "ExplicitConstructor(int)" << std::endl; }
        // C++23: explicit(bool) 可以条件性 explicit
    };
    
    void demo_default_delete() {
        std::cout << "\n=== 10.1 default 和 delete ===" << std::endl;
        
        // delete 用法示例
        void* operator new(std::size_t) = delete;  // 禁止 heap 分配
        void operator delete(void*) = delete;
        
        NonCopyable nc1;
        // NonCopyable nc2 = nc1;  // Error! 拷贝被禁止
        
        // delete 在重载解析中的应用
        // 禁止特定类型的函数调用
        auto f = [](int) {};
        // f(3.14);  // Error! double 参数被删除
        
        // default 用法
        struct Trivial {
            int x;
            double y;
            // 编译器自动生成: 拷贝构造、移动构造、拷贝赋值、移动赋值、析构
            // trivial 类型，可 std::memcpy
        };
    }
}

// ============================================================================
// 章节 11: noexcept - 异常规范
// ============================================================================
// 宏观设计: 就像"安全承诺书"——告诉编译器哪些函数不会抛出异常
// 底层原理: noexcept 是编译期属性，影响异常展开 (stack unwinding)
//          noexcept 函数可以不使用 try-catch 展开栈
// HPC 考量: noexcept 允许编译器做激进优化，move/析构函数默认 noexcept
// ============================================================================

namespace chapter_noexcept {
    
    // 明确声明不抛出异常
    void safe_func() noexcept {
        // 如果抛出异常，调用 std::terminate()
    }
    
    // 条件 noexcept
    template<typename T>
    void move_if_noexcept(T& x) noexcept(std::is_nothrow_move_constructible<T>::value) {
        // ...
    }
    
    // noexcept 表达式: 编译期检查函数是否 noexcept
    void demo_noexcept_expr() {
        std::cout << "\n=== 11.1 noexcept 规范 ===" << std::endl;
        
        std::cout << "noexcept(safe_func()): " << noexcept(safe_func()) << std::endl;
        std::cout << "noexcept(int): " << noexcept(int()) << std::endl;
        
        // 模板中的 noexcept
        std::vector<int> v = {1, 2, 3};
        std::cout << "noexcept(move(v)): " << noexcept(std::move(v)) << std::endl;
        
        // noexcept 在移动语义中的重要性
        // 如果移动构造函数不是 noexcept，很多 STL 容器会拒绝使用
    }
    
    // noexcept 运算符
    static_assert(noexcept(safe_func()), "safe_func should be noexcept");
}

// ============================================================================
// 章节 12: 内存对齐 (Alignment)
// ============================================================================
// 宏观设计: 就像"标准化零件箱"——每种零件有固定大小格子存放
// 底层原理: alignas 指定对齐要求，alignof 查询对齐值
// HPC 考量: 正确的内存对齐是 SIMD 和 Cache 优化的基础
// ============================================================================

namespace chapter_alignment {
    
    // 指定对齐值 (必须是 2 的幂)
    struct alignas(16) Aligned16 {
        int x;
        int y;
        int z;
        int w;
    };
    
    // 对齐到 cache line (常见 64 字节)
    struct alignas(64) CacheLineAligned {
        char data[64];
    };
    
    // alignas 可以组合使用
    struct alignas(32) alignas(16) MultiAlign {  // 取较大的值: 32
        int x;
    };
    
    void demo_alignment() {
        std::cout << "\n=== 12.1 内存对齐 ===" << std::endl;
        
        std::cout << "alignof(int): " << alignof(int) << std::endl;
        std::cout << "alignof(double): " << alignof(double) << std::endl;
        std::cout << "alignof(Aligned16): " << alignof(Aligned16) << std::endl;
        std::cout << "sizeof(Aligned16): " << sizeof(Aligned16) << std::endl;
        
        std::cout << "alignof(CacheLineAligned): " << alignof(CacheLineAligned) << std::endl;
        std::cout << "sizeof(CacheLineAligned): " << sizeof(CacheLineAligned) << std::endl;
        
        // std::align 用于运行时对齐
        std::align(16, 16, nullptr, std::size_t{});
    }
}

// ============================================================================
// 章节 13: std::tuple - 元组
// ============================================================================
// 宏观设计: 就像"标准化集装箱"——可以装任意类型的货物
// 底层原理: 模板元编程生成不同类型的异构容器
// HPC 考量: 零开销抽象，通过编译期索引访问
// ============================================================================

namespace chapter_tuple {
    
    void demo_tuple() {
        std::cout << "\n=== 13.1 std::tuple ===" << std::endl;
        
        // 创建 tuple
        std::tuple<int, double, std::string> t1(42, 3.14, "hello");
        
        // 访问元素
        std::cout << "get<0>(t1): " << std::get<0>(t1) << std::endl;
        std::cout << "get<1>(t1): " << std::get<1>(t1) << std::endl;
        std::cout << "get<2>(t1): " << std::get<2>(t1) << std::endl;
        
        // C++17: 结构化绑定
        auto [id, value, name] = t1;
        std::cout << "Structured binding: " << id << ", " << value << ", " << name << std::endl;
        
        // tuple 大小和比较
        std::cout << "tuple_size: " << std::tuple_size<decltype(t1)>::value << std::endl;
        
        // 连接 tuple
        std::tuple<int, int> t2(1, 2);
        std::tuple<int, int, int, int> t3 = std::tuple_cat(t2, t2);
        std::cout << "tuple_cat size: " << std::tuple_size<decltype(t3)>::value << std::endl;
    }
}

// ============================================================================
// 章节 14: std::function 和 std::bind
// ============================================================================
// 宏观设计: 就像"通用函数适配器"——把任何可调用对象包装成统一接口
// 底层原理: 类型擦除 (type erasure) 实现，存储函数指针/lambda/函数对象
// HPC 考量: ⚠️ 有额外的堆分配和虚函数调用开销，避免在热路径使用
// ============================================================================

namespace chapter_function_bind {
    
    int add(int a, int b) { return a + b; }
    
    struct Multiply {
        int operator()(int a, int b) const { return a * b; }
    };
    
    void demo_function() {
        std::cout << "\n=== 14.1 std::function ===" << std::endl;
        
        // 存储函数指针
        std::function<int(int, int)> f1 = add;
        std::cout << "f1(3, 4) = " << f1(3, 4) << std::endl;
        
        // 存储 lambda
        std::function<int(int, int)> f2 = [](int a, int b) { return a - b; };
        std::cout << "f2(10, 3) = " << f2(10, 3) << std::endl;
        
        // 存储函数对象
        std::function<int(int, int)> f3 = Multiply();
        std::cout << "f3(5, 6) = " << f3(5, 6) << std::endl;
        
        // std::function 可为空
        std::function<int(int, int)> empty;
        if (!empty) {
            std::cout << "empty function is false (not empty?)" << std::endl;
        }
    }
    
    void demo_bind() {
        std::cout << "\n=== 14.2 std::bind ===" << std::endl;
        
        // 绑定参数
        auto add5 = std::bind(add, 5, std::placeholders::_1);
        std::cout << "add5(10) = " << add5(10) << std::endl;
        
        // 调整参数顺序
        auto swap_args = std::bind(add, std::placeholders::_2, std::placeholders::_1);
        std::cout << "swap_args(3, 4) = " << swap_args(3, 4) << std::endl;
        
        // 绑定成员函数
        struct MyClass {
            int value = 100;
            int add(int x) const { return value + x; }
        };
        
        MyClass obj;
        auto bound_method = std::bind(&MyClass::add, &obj, std::placeholders::_1);
        std::cout << "bound_method(50) = " << bound_method(50) << std::endl;
        
        // ⚠️ 注意: C++14 之后，lambda 基本上取代了 std::bind
        //         lambda 更清晰、更容易被内联优化
    }
}

// ============================================================================
// 章节 15: 线程和同步 (Threading)
// ============================================================================
// 宏观设计: 就像"多条流水线同时作业"——并行处理任务
// 底层原理: 操作系统线程库 wrapper
// HPC 考量: 线程创建有开销，谨慎使用线程池；关注锁竞争
// ============================================================================

namespace chapter_threading {
    
    std::mutex mtx;  // 互斥锁
    std::atomic<int> counter{0};  // 原子操作
    
    void worker(int id, int iterations) {
        for (int i = 0; i < iterations; ++i) {
            // 原子操作，无锁
            counter++;
            
            // 加锁区域
            std::lock_guard<std::mutex> lock(mtx);  // RAII 锁
            // ⚠️ LOCK: 锁竞争 - HPC 考虑无锁数据结构
            std::cout << "Worker " << id << ": " << counter << std::endl;
        }
    }
    
    void demo_thread() {
        std::cout << "\n=== 15.1 线程 ===" << std::endl;
        
        std::thread t1(worker, 1, 3);
        std::thread t2(worker, 2, 3);
        
        t1.join();
        t2.join();
        
        std::cout << "Final counter: " << counter << std::endl;
    }
    
    // ----------------------------------------------------------------------------
    // 15.2 std::atomic - 原子操作
    // ----------------------------------------------------------------------------
    
    void demo_atomic() {
        std::cout << "\n=== 15.2 std::atomic ===" << std::endl;
        
        std::atomic<int> a(0);
        std::atomic<long long> ll(0);
        
        // 原子操作
        a.fetch_add(1);
        a.store(10);
        int old = a.exchange(20);
        
        std::cout << "a = " << a.load() << ", old = " << old << std::endl;
        
        // 内存序 (memory order)
        // std::memory_order_relaxed: 最宽松，不保证顺序
        // std::memory_order_acquire: 获取
        // std::memory_order_release: 释放
        // std::memory_order_seq_cst: 顺序一致 (默认，最安全)
    }
    
    // ----------------------------------------------------------------------------
    // 15.3 std::condition_variable - 条件变量
    // ----------------------------------------------------------------------------
    
    std::condition_variable cv;
    bool ready = false;
    
    void consumer() {
        std::unique_lock<std::mutex> lock(mtx);
        cv.wait(lock, [] { return ready; });  // 等待 ready 为 true
        std::cout << "Consumer: ready!" << std::endl;
    }
    
    void producer() {
        std::this_thread::sleep_for(std::chrono::milliseconds(100));
        {
            std::lock_guard<std::mutex> lock(mtx);
            ready = true;
        }
        cv.notify_one();  // 通知一个等待线程
    }
    
    void demo_condition_variable() {
        std::cout << "\n=== 15.3 std::condition_variable ===" << std::endl;
        
        std::thread t1(consumer);
        std::thread t2(producer);
        
        t1.join();
        t2.join();
    }
}

// ============================================================================
// 章节 16: 正则表达式 (Regex)
// ============================================================================
// 宏观设计: 就像"模式识别器"——用规则描述要匹配的内容
// 底层原理: NFA/DFA 正则引擎
// HPC 考量: ⚠️ 正则匹配有性能开销，频繁使用考虑编译成正则对象
// ============================================================================

namespace chapter_regex {
    
    void demo_regex() {
        std::cout << "\n=== 16.1 正则表达式 ===" << std::endl;
        
        // 编译正则表达式 (性能优化)
        std::regex email_pattern(R"([a-zA-Z0-9._%+-]+@[a-zA-Z0-9.-]+\.[a-zA-Z]{2,}))");
        
        std::string text = "Contact us at info@example.com or support@company.org";
        
        // 查找所有匹配
        for (std::sregex_iterator it(text.begin(), text.end(), email_pattern);
             it != std::sregex_iterator(); ++it) {
            std::smatch match = *it;
            std::cout << "Found: " << match.str() << std::endl;
        }
        
        // 验证
        std::string email = "test@test.com";
        if (std::regex_match(email, email_pattern)) {
            std::cout << "Valid email: " << email << std::endl;
        }
    }
}

// ============================================================================
// 章节 17: 随机数 (Random)
// ============================================================================
// 宏观设计: 就像"高精度随机数生成器"——比 rand() 更专业
// 底层原理: 多种引擎 (Mersenne Twister, Subtract with Carry 等)
// HPC 考量: 选择合适的引擎和分布，避免序列化
// ============================================================================

namespace chapter_random {
    
    void demo_random() {
        std::cout << "\n=== 17.1 随机数 ===" << std::endl;
        
        // 高质量随机数生成器
        std::mt19937 rng(42);  // 种子
        
        // 均匀分布 [0, 99]
        std::uniform_int_distribution<int> dist_int(0, 99);
        std::cout << "Uniform int: ";
        for (int i = 0; i < 5; ++i) {
            std::cout << dist_int(rng) << " ";
        }
        std::cout << std::endl;
        
        // 均匀浮点数 [0.0, 1.0)
        std::uniform_real_distribution<double> dist_real(0.0, 1.0);
        std::cout << "Uniform real: ";
        for (int i = 0; i < 5; ++i) {
            std::cout << dist_real(rng) << " ";
        }
        std::cout << std::endl;
        
        // 正态分布
        std::normal_distribution<double> dist_normal(0.0, 1.0);
        std::cout << "Normal: ";
        for (int i = 0; i < 5; ++i) {
            std::cout << dist_normal(rng) << " ";
        }
        std::cout << std::endl;
    }
}

// ============================================================================
// 章节 18: 时间库 (Chrono)
// ============================================================================
// 宏观设计: 就像"高精度计时器"——测量时间间隔
// 底层原理: 编译期单位系统 (避免单位混淆)
// HPC 考量: 高精度计时用于性能分析
// ============================================================================

namespace chapter_chrono {
    
    void demo_chrono() {
        std::cout << "\n=== 18.1 时间库 ===" << std::endl;
        
        using namespace std::chrono;
        
        // 持续时间
        duration<double, std::milli> ms(100);
        std::cout << "100 ms = " << ms.count() << " ms" << std::endl;
        
        // 时间点
        auto now = steady_clock::now();
        
        // 睡眠
        auto start = high_resolution_clock::now();
        std::this_thread::sleep_for(milliseconds(10));
        auto end = high_resolution_clock::now();
        
        auto elapsed = duration_cast<microseconds>(end - start);
        std::cout << "Slept for " << elapsed.count() << " us" << std::endl;
        
        // 时钟转换
        std::time_t now_c = system_clock::to_time_t(system_clock::now());
        std::cout << "Current time: " << std::ctime(&now_c);
    }
}

// ============================================================================
// 章节 19: decltype(auto) - C++14 特性回溯
// ============================================================================
// C++14: 简化 decltype 用法
// ============================================================================

namespace chapter_decltype_auto {
    
    // decltype(auto) 自动推导返回值类型，保持引用和 cv 限定符
    decltype(auto) get_value(int& x) {
        return x;  // 返回 int&
    }
    
    decltype(auto) get_value2(int& x) {
        return (x);  // 返回 int& - 注意括号!
    }
    
    void demo_decltype_auto() {
        std::cout << "\n=== 19.1 decltype(auto) ===" << std::endl;
        
        int x = 42;
        auto y = get_value(x);   // y is int
        decltype(auto) z = get_value(x);  // z is int&
        
        z = 100;
        std::cout << "x = " << x << ", z = " << z << std::endl;
    }
}

// ============================================================================
// 主函数 - 运行所有演示
// ============================================================================

int main() {
    std::cout << "===============================================" << std::endl;
    std::cout << "       C++11 现代特性全面教程" << std::endl;
    std::cout << "===============================================" << std::endl;
    
    // 章节 1: 类型推导
    chapter_type_deduction::demo_auto();
    chapter_type_deduction::demo_decltype();
    chapter_type_deduction::demo_trailing_return();
    
    // 章节 2: Lambda
    chapter_lambda::demo_basic_lambda();
    chapter_lambda::demo_capture_list();
    chapter_lambda::demo_lambda_as_callback();
    chapter_lambda::demo_lambda_with_std_function();
    chapter_lambda::demo_lambda_traits();
    
    // 章节 3: constexpr
    chapter_constexpr::demo_constexpr_function();
    chapter_constexpr::demo_constexpr_variable();
    chapter_constexpr::demo_constexpr_class();
    chapter_constexpr::demo_static_assert();
    
    // 章节 4: 智能指针
    chapter_smart_pointers::demo_unique_ptr();
    chapter_smart_pointers::demo_shared_ptr();
    chapter_smart_pointers::demo_custom_deleter();
    
    // 章节 5: 移动语义
    chapter_move_semantics::demo_move_semantics();
    chapter_move_semantics::demo_move_implementation();
    chapter_move_semantics::demo_perfect_forwarding();
    chapter_move_semantics::demo_forward_principle();
    
    // 章节 6: 初始化列表
    chapter_initializer_list::demo_initializer_list();
    chapter_initializer_list::demo_std_array();
    
    // 章节 7: nullptr
    chapter_nullptr::demo_nullptr();
    
    // 章节 8: 范围 for
    chapter_range_for::demo_range_for();
    
    // 章节 9: override/final
    chapter_override_final::demo_override_final();
    
    // 章节 10: default/delete
    chapter_default_delete::demo_default_delete();
    
    // 章节 11: noexcept
    chapter_noexcept::demo_noexcept_expr();
    
    // 章节 12: 内存对齐
    chapter_alignment::demo_alignment();
    
    // 章节 13: tuple
    chapter_tuple::demo_tuple();
    
    // 章节 14: function/bind
    chapter_function_bind::demo_function();
    chapter_function_bind::demo_bind();
    
    // 章节 15: 线程
    chapter_threading::demo_thread();
    chapter_threading::demo_atomic();
    chapter_threading::demo_condition_variable();
    
    // 章节 16: 正则
    chapter_regex::demo_regex();
    
    // 章节 17: 随机数
    chapter_random::demo_random();
    
    // 章节 18: 时间
    chapter_chrono::demo_chrono();
    
    // 章节 19: decltype(auto)
    chapter_decltype_auto::demo_decltype_auto();
    
    std::cout << "\n===============================================" << std::endl;
    std::cout << "           C++11 特性演示完成!" << std::endl;
    std::cout << "===============================================" << std::endl;
    
    return 0;
}
