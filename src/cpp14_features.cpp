/**
 * =============================================================================
 * C++14 现代特性教程
 * =============================================================================
 * 
 * 本文件系统展示 C++14 引入的特性
 * C++14 是 C++11 之后的增量更新，主要是对 C++11 功能的增强和扩展
 * 
 * C++14 (2014) - 渐进式增强
 * 核心主题: 完善 C++11，引入更多"可用性"特性
 * 
 * =============================================================================
 */

#define _CRT_SECURE_NO_WARNINGS

#include <iostream>
#include <vector>
#include <string>
#include <memory>
#include <array>
#include <map>
#include <set>
#include <algorithm>
#include <chrono>
#include <type_traits>
#include <utility>
#include <cstdint>
#include <initializer_list>
#include <functional>
#include <thread>
#include <atomic>
#include <iomanip>

// ============================================================================
// 章节 1: 泛型 Lambda (Generic Lambda)
// ============================================================================
// 宏观设计: 就像"万能模具"——不再为每种尺寸单独开模
//          一个模具可以适应不同规格的产品
// 底层原理: 编译器为每个使用的类型生成对应的函数调用运算符
// HPC 考量: 泛型 lambda 本质是模板，性能与手写模板等价
// ============================================================================

namespace chapter_generic_lambda {
    
    // C++11 等价写法: 使用模板 (移到 namespace 级别)
    struct AddTemplate {
        template<typename T, typename U>
        auto operator()(T a, U b) const { return a + b; }
    };
    
    void demo_generic_lambda() {
        std::cout << "\n=== 1.1 泛型 Lambda ===" << std::endl;
        
        // C++14 泛型 lambda - 参数使用 auto
        auto add = [](auto a, auto b) { return a + b; };
        
        // 不同类型的组合
        std::cout << "add(3, 4) = " << add(3, 4) << std::endl;
        std::cout << "add(3.14, 2.86) = " << add(3.14, 2.86) << std::endl;
        std::cout << "add(3, 2.5) = " << add(3, 2.5) << std::endl;
        
        // C++11 等价写法
        AddTemplate add2;
        std::cout << "Template version: add2(3, 4) = " << add2(3, 4) << std::endl;
        
        // 泛型 lambda 用于容器算法
        std::vector<int> v1 = {1, 2, 3};
        std::vector<int> v2 = {10, 20, 30};
        std::vector<int> result(3);
        
        std::transform(v1.begin(), v1.end(), v2.begin(), result.begin(),
                       [](auto a, auto b) { return a + b; });
        
        std::cout << "v1 + v2 = ";
        for (int x : result) std::cout << x << " ";
        std::cout << std::endl;
        
        // 泛型 lambda 与 std::function
        // ⚠️ 注意: 泛型 lambda 不能直接赋值给 std::function
        // std::function<int(int, int)> f = add;  // Error! add 是模板
        // 需要显式指定类型:
        std::function<int(int, int)> f = [](auto a, auto b) { return int(a + b); };
    }
    
    // ----------------------------------------------------------------------------
    // 1.2 Lambda 捕获表达式 (C++14)
    // ----------------------------------------------------------------------------
    // 初始化捕获: 可以在捕获时进行初始化或移动
    
    void demo_init_capture() {
        std::cout << "\n=== 1.2 Lambda 初始化捕获 ===" << std::endl;
        
        // C++11: 无法捕获 lambda 本身
        // C++14: 初始化捕获 [x = expr]
        
        // 移动捕获
        auto vec = std::vector<int>{1, 2, 3, 4, 5};
        auto moved = [v = std::move(vec)]() {
            std::cout << "Moved vector size: ";
            for (int x : v) std::cout << x << " ";
            std::cout << std::endl;
        };
        moved();
        // vec 现在为空！
        
        // 常量捕获
        auto ptr = std::make_unique<int>(42);
        auto capture_ptr = [p = std::move(ptr)]() {
            std::cout << "Captured pointer value: " << *p << std::endl;
        };
        capture_ptr();
        
        // 表达式捕获
        int x = 10;
        auto capture_expr = [y = x + 5]() {
            std::cout << "Captured expression: " << y << std::endl;
        };
        capture_expr();
    }
}

// ============================================================================
// 章节 2: constexpr 扩展
// ============================================================================
// 宏观设计: 就像"更大型的预制工厂"——可以处理更复杂的预制任务
// 底层原理: C++14 放松了 constexpr 的限制，允许更多语句
// HPC 考量: 编译期计算能力大幅提升
// ============================================================================

namespace chapter_constexpr扩展 {
    
    // C++11: constexpr 函数只能有一条 return 语句
    // C++14: constexpr 函数可以包含:
    //   - 多个声明
    //   - 条件分支 (if/else)
    //   - 循环 (for, while, do-while)
    //   - constexpr lambda
    
    // C++14 constexpr: 允许分支
    constexpr int factorial_cpp14(int n) {
        int result = 1;
        for (int i = 2; i <= n; ++i) {
            result *= i;
        }
        return result;
    }
    
    // C++14 constexpr: 允许递归和分支
    constexpr int fibonacci(int n) {
        if (n <= 1) return n;
        return fibonacci(n - 1) + fibonacci(n - 2);
    }
    
    // C++14 constexpr: 允许更复杂的计算
    constexpr int clamp(int val, int min_val, int max_val) {
        if (val < min_val) return min_val;
        if (val > max_val) return max_val;
        return val;
    }
    
    // C++14 constexpr 数组
    constexpr int array_size = 10;
    constexpr int data[array_size] = {0, 1, 2, 3, 4, 5, 6, 7, 8, 9};
    
    void demo_constexpr_cpp14() {
        std::cout << "\n=== 2.1 constexpr 扩展 ===" << std::endl;
        
        // 编译期计算
        constexpr int fact5 = factorial_cpp14(5);
        static_assert(fact5 == 120, "factorial compile-time");
        std::cout << "factorial_cpp14(5) = " << fact5 << std::endl;
        
        constexpr int fib7 = fibonacci(7);
        static_assert(fib7 == 13, "fibonacci compile-time");
        std::cout << "fibonacci(7) = " << fib7 << std::endl;
        
        constexpr int clamped = clamp(100, 0, 50);
        static_assert(clamped == 50, "clamp compile-time");
        std::cout << "clamp(100, 0, 50) = " << clamped << std::endl;
        
        // 运行时计算
        int runtime_val = 7;
        int runtime_result = factorial_cpp14(runtime_val);
        std::cout << "runtime factorial_cpp14(7) = " << runtime_result << std::endl;
    }
    
    // ----------------------------------------------------------------------------
    // 2.2 constexpr lambda (C++17 特性，注释说明)
    // ----------------------------------------------------------------------------
    
    void demo_constexpr_lambda() {
        std::cout << "\n=== 2.2 constexpr lambda ===" << std::endl;
        
        // C++17: constexpr lambda
        // constexpr auto square = [](int x) constexpr { return x * x; };
        // static_assert(square(5) == 25, "constexpr lambda");
        
        // C++14 可以用普通 lambda
        auto square = [](int x) { return x * x; };
        std::cout << "square(5) = " << square(5) << std::endl;
        
        // constexpr 函数 (C++11 已有)
        constexpr int fact5 = factorial_cpp14(5);
        static_assert(fact5 == 120, "constexpr factorial");
        
        std::cout << "constexpr function works! factorial_cpp14(5) = " << fact5 << std::endl;
    }
}

// ============================================================================
// 章节 3: 变量模板 (Variable Templates)
// ============================================================================
// 宏观设计: 就像"参数化模具"——不再为每种类型定制变量
//          而是用模板生成变量
// 底层原理: 模板不仅可以是类/函数，还可以是变量
// HPC 考量: 编译期常量表达式的便利工具
// ============================================================================

namespace chapter_variable_templates {
    
    // C++14 变量模板
    // 就像为每种类型提供一个"标准值"
    
    template<typename T>
    constexpr T PI = T(3.1415926535897932384626433832795);
    
    // 偏特化: 为不同类型提供不同值
    template<>
    constexpr float PI<float> = 3.14159f;
    
    template<>
    constexpr double PI<double> = 3.14159265358979;
    
    // 变量模板用于类型萃取
    template<typename T>
    constexpr bool is_integral_v = std::is_integral<T>::value;
    
    template<typename T>
    constexpr bool is_pointer_v = std::is_pointer<T>::value;
    
    // C++17 标准库也使用了变量模板:
    // std::is_same_v<T, U> (C++17)
    // std::is_integral_v<T> (C++17)
    // std::conjunction_v<T...> (C++17)
    
    void demo_variable_template() {
        std::cout << "\n=== 3.1 变量模板 ===" << std::endl;
        
        std::cout << "PI<int> = " << PI<int> << std::endl;
        std::cout << "PI<float> = " << PI<float> << std::endl;
        std::cout << "PI<double> = " << PI<double> << std::endl;
        
        // 类型萃取
        std::cout << "is_integral_v<int> = " << is_integral_v<int> << std::endl;
        std::cout << "is_integral_v<double> = " << is_integral_v<double> << std::endl;
        std::cout << "is_pointer_v<int*> = " << is_pointer_v<int*> << std::endl;
    }
    
    // ----------------------------------------------------------------------------
    // 3.2 变量模板与模板参数包
    // ----------------------------------------------------------------------------
    
    template<typename... Args>
    constexpr bool always_false = false;  // 用于编译期类型检查
    
    void demo_variadic_template() {
        std::cout << "\n=== 3.2 变量模板与参数包 ===" << std::endl;
        
        // 变量模板可以与模板参数包结合
        // 用于模板元编程中的类型检查
    }
}

// ============================================================================
// 章节 4: 二进制字面量与数字分隔符
// ============================================================================
// 宏观设计: 就像"更清晰的配料表"——用更易读的方式表示数值
// 底层原理: 编译器直接解析，不影响运行时
// HPC 考量: 无运行时开销，提高代码可读性
// ============================================================================

namespace chapter_binary_literals {
    
    void demo_binary_literals() {
        std::cout << "\n=== 4.1 二进制字面量 ===" << std::endl;
        
        // C++14: 二进制字面量 (0b/0B 前缀)
        int binary = 0b1010;      // 十进制 10
        int binary2 = 0B11111111; // 十进制 255
        
        std::cout << "0b1010 = " << binary << std::endl;
        std::cout << "0B11111111 = " << binary2 << std::endl;
        
        // 位域操作更清晰
        constexpr int FLAG_READ = 0b0001;
        constexpr int FLAG_WRITE = 0b0010;
        constexpr int FLAG_EXEC = 0b0100;
        constexpr int ALL_FLAGS = FLAG_READ | FLAG_WRITE | FLAG_EXEC;
        
        std::cout << "ALL_FLAGS = " << ALL_FLAGS << std::endl;
    }
    
    void demo_digit_separators() {
        std::cout << "\n=== 4.2 数字分隔符 ===" << std::endl;
        
        // C++14: 单引号作为数字分隔符
        long long billion = 1'000'000'000;
        long long mask = 0b1111'0000'1111'0000;
        double pi = 3.141'592'653'589'793;
        
        std::cout << "billion = " << billion << std::endl;
        std::cout << "mask = " << std::hex << mask << std::dec << std::endl;
        std::cout << "pi = " << pi << std::endl;
        
        // 常量表达式中也可以使用
        constexpr int megabyte = 1'048'576;
        static_assert(megabyte == 1024 * 1024, "megabyte");
    }
}

// ============================================================================
// 章节 5: [[deprecated]] 属性
// ============================================================================
// 宏观设计: 就像"渐进式退役警告"——标记过时的 API，提醒使用者迁移
// 底层原理: 编译器在使用 deprecated 函数时发出警告
// HPC 考量: 零运行时开销，编译期警告
// ============================================================================

namespace chapter_deprecated {
    
    // 标记为废弃的函数
    [[deprecated("Use new_func instead")]]
    void old_func() {
        std::cout << "old_func is deprecated!" << std::endl;
    }
    
    void new_func() {
        std::cout << "new_func is the recommended function" << std::endl;
    }
    
    // 标记为废弃的类
    [[deprecated]]
    class OldClass {
    public:
        void method() {}
    };
    
    class NewClass {
    public:
        void method() {}
    };
    
    void demo_deprecated() {
        std::cout << "\n=== 5.1 [[deprecated]] 属性 ===" << std::endl;
        
        // 使用新函数
        new_func();
        
        // ⚠️ 编译时会发出警告
        // old_func();  // 取消注释会看到警告
        
        // 标记为 deprecated 的变量
        [[deprecated]]
        int old_variable = 42;
        
        std::cout << "deprecated attribute demo complete" << std::endl;
    }
}

// ============================================================================
// 章节 6: std::make_unique
// ============================================================================
// 宏观设计: 就像"标准化的装配流程"——统一创建智能指针的方式
// 底层原理: C++11 的 std::unique_ptr 没有 make_unique
//          C++14 添加，使代码更简洁安全
// HPC 考量: 零开销包装，与直接 new 等价
// ============================================================================

namespace chapter_make_unique {
    
    class Resource {
    public:
        Resource(int v) : value(v) {
            std::cout << "Resource " << value << " created" << std::endl;
        }
        ~Resource() {
            std::cout << "Resource " << value << " destroyed" << std::endl;
        }
        int value;
    };
    
    void demo_make_unique() {
        std::cout << "\n=== 6.1 std::make_unique ===" << std::endl;
        
        // C++14: make_unique (推荐)
        auto ptr1 = std::make_unique<Resource>(1);
        
        // C++11 等价 (较繁琐)
        std::unique_ptr<Resource> ptr2(new Resource(2));
        
        // make_unique 数组
        auto arr = std::make_unique<int[]>(10);
        arr[0] = 42;
        
        // ⚠️ 注意: C++11 没有 make_unique 的原因
        // 当时考虑是否应该统一用 make_shared 统一管理
        // 最终决定也添加 make_unique
        
        std::cout << "ptr1->value = " << ptr1->value << std::endl;
    }
}

// ============================================================================
// 章节 7: std::exchange
// ============================================================================
// 宏观设计: 就像"原子性替换"——赋予新值并返回旧值
// 底层原理: 原子性操作，不使用锁
// HPC 考量: 零开销，可以替代手写的 swap 模式
// ============================================================================

namespace chapter_exchange {
    
    void demo_exchange() {
        std::cout << "\n=== 7.1 std::exchange ===" << std::endl;
        
        // std::exchange: 替换值并返回旧值
        int old_val = 10;
        int new_val = std::exchange(old_val, 20);
        
        std::cout << "old_val was: " << new_val << std::endl;
        std::cout << "old_val now: " << old_val << std::endl;
        
        // 在类中使用
        class Widget {
        public:
            int data = 0;
            int reset() {
                // 将 data 重置为默认值，返回旧值
                return std::exchange(data, 0);
            }
        };
        
        Widget w;
        w.data = 42;
        int old = w.reset();
        
        std::cout << "Widget old value: " << old << ", new value: " << w.data << std::endl;
        
        // 典型用法: 实现移动语义
        // 替代手写的: T old = std::move(obj); obj = T(); 
    }
}

// ============================================================================
// 章节 8: std::quoted (字符串引用)
// ============================================================================
// 宏观设计: 就像"带引号的输入输出"——处理带空格的字符串
// 底层原理: 在字符串两端添加引号，处理转义字符
// HPC 考量: 格式化工具，无运行时开销变化
// ============================================================================

namespace chapter_quoted {
    
    void demo_quoted() {
        std::cout << "\n=== 8.1 std::quoted ===" << std::endl;
        
        #include <iomanip>
        
        std::string text = "Hello World";
        std::string with_space = "Hello  World";  // 两个空格
        
        std::cout << "Without quoted: " << text << std::endl;
        std::cout << "With quoted: " << std::quoted(text) << std::endl;
        std::cout << "With space quoted: " << std::quoted(with_space) << std::endl;
        
        // 配合文件流使用
        // std::ifstream file("data.txt");
        // std::string read_str;
        // file >> std::quoted(read_str);  // 读取带引号的字符串
    }
}

// ============================================================================
// 章节 9: std::integer_sequence
// ============================================================================
// 宏观设计: 就像"编译期序号生成器"——在编译期生成整数序列
// 底层原理: 模板元编程工具，用于解包参数包
// HPC 考量: 编译期计算，零运行时开销
// ============================================================================

namespace chapter_integer_sequence {
    
    // 打印所有元素
    template<typename T, T... Is>
    void print_sequence(std::integer_sequence<T, Is...>) {
        ((std::cout << Is << " "), ...);  // C++17 fold expression
    }
    
    // 将 integer_sequence 转为数组
    template<size_t... Is>
    constexpr auto make_array_from_indices(std::index_sequence<Is...>) {
        return std::array<size_t, sizeof...(Is)>{Is...};
    }
    
    // 实用例子: 展开参数包
    template<typename F, typename Tuple, size_t... Is>
    void for_each_impl(F&& func, Tuple&& tuple, std::index_sequence<Is...>) {
        (func(std::get<Is>(tuple)), ...);
    }
    
    template<typename F, typename Tuple>
    void for_each_tuple(F&& func, Tuple&& tuple) {
        constexpr size_t N = std::tuple_size<std::remove_reference_t<Tuple>>::value;
        for_each_impl(func, tuple, std::make_index_sequence<N>{});
    }
    
    void demo_integer_sequence() {
        std::cout << "\n=== 9.1 std::integer_sequence ===" << std::endl;
        
        // 使用预定义的索引序列
        using Indices = std::index_sequence<0, 1, 2, 3, 4>;
        print_sequence(Indices{});
        
        // 生成序列
        auto seq = std::make_index_sequence<5>{};
        print_sequence(seq);
        
        // make_array
        auto arr = make_array_from_indices(std::make_index_sequence<10>{});
        std::cout << "\nArray from indices: ";
        for (size_t x : arr) std::cout << x << " ";
        std::cout << std::endl;
        
        // 遍历 tuple
        auto tuple = std::make_tuple(1, 2.5, "hello");
        for_each_tuple([](auto&& val) { std::cout << val << " "; }, tuple);
        std::cout << std::endl;
    }
}

// ============================================================================
// 章节 10: std::decltype(auto)
// ============================================================================
// 宏观设计: 就像"智能类型复制"——自动保持引用的属性
// 底层原理: 结合 auto 和 decltype 的优点
// HPC 考量: 零运行时开销，纯编译期类型推导
// ============================================================================

namespace chapter_decltype_auto {
    
    // decltype(auto) 的关键特性:
    // - 使用 decltype 的推导规则
    // - 但使用 auto 的语法
    
    int& get_int_ref(int& x) { return x; }
    const int& get_const_int_ref(int& x) { return x; }
    int get_int(int& x) { return x; }
    
    // 使用 decltype(auto) 保持引用属性
    decltype(auto) call_get_int_ref(int& x) { return get_int_ref(x); }
    decltype(auto) call_get_const_int_ref(int& x) { return get_const_int_ref(x); }
    decltype(auto) call_get_int(int& x) { return get_int(x); }
    
    void demo_decltype_auto() {
        std::cout << "\n=== 10.1 std::decltype(auto) ===" << std::endl;
        
        int value = 42;
        
        // 推导为 int&
        decltype(auto) ref_result = call_get_int_ref(value);
        static_assert(std::is_same<decltype(ref_result), int&>::value, "");
        ref_result = 100;
        std::cout << "value after ref change: " << value << std::endl;
        
        // 推导为 const int&
        decltype(auto) const_ref_result = call_get_const_int_ref(value);
        static_assert(std::is_same<decltype(const_ref_result), const int&>::value, "");
        
        // 推导为 int (值)
        decltype(auto) val_result = call_get_int(value);
        static_assert(std::is_same<decltype(val_result), int>::value, "");
        
        // 对比: auto 会丢失引用
        // auto auto_ref_result = call_get_int_ref(value);  // int，不是 int&!
        
        std::cout << "decltype(auto) demo complete" << std::endl;
    }
}

// ============================================================================
// 章节 11: 更宽松的 constexpr
// ============================================================================
// C++14 对 constexpr 的其他放松
// ============================================================================

namespace chapter_relaxed_constexpr {
    
    // C++11: 构造函数必须是空族
    // C++14: 构造函数可以包含更多语句
    
    class Point {
    public:
        int x, y;
        
        // C++14 constexpr 构造函数
        constexpr Point(int x_, int y_) : x(x_), y(y_) {
            // 可以包含赋值语句
            // C++11 不允许
        }
        
        constexpr Point() : x(0), y(0) {}
        
        // C++14 constexpr 成员函数可以修改 mutable 成员
    };
    
    // C++14 允许 constexpr 虚函数吗? 不，那是 C++20
    // 但 constexpr 可以用于更多场景
    
    // C++14 constexpr 可以使用 std::array (简单初始化)
    constexpr std::array<int, 5> create_array() {
        return std::array<int, 5>{1, 2, 3, 4, 5};
    }
    
    void demo_relaxed_constexpr() {
        std::cout << "\n=== 11.1 更宽松的 constexpr ===" << std::endl;
        
        constexpr Point p1(1, 2);
        constexpr Point p2;
        
        // 简单 constexpr array
        constexpr auto arr = create_array();
        static_assert(arr[0] == 1, "constexpr array");
        
        std::cout << "Point(" << p1.x << ", " << p1.y << ")" << std::endl;
        std::cout << "Array first: " << arr[0] << std::endl;
    }
}

// ============================================================================
// 章节 12: 类型别名模板 (Type Alias Templates)
// ============================================================================
// C++11/14 完善了 using 关键字用于类型别名
// ============================================================================

namespace chapter_type_alias {
    
    // 函数指针类型别名
    using FuncPtr = int(*)(int, int);
    
    // 模板类型别名
    template<typename T>
    using Vec = std::vector<T>;
    
    // 带默认参数的模板别名
    template<typename T>
    using StringMap = std::map<std::string, T>;
    
    // 使用 using vs typedef
    // using 更清晰: 左边是名字，右边是类型
    // typedef int (*FuncPtr)(int, int);  // 较难读
    // using FuncPtr = int(*)(int, int);  // 更清晰
    
    void demo_type_alias() {
        std::cout << "\n=== 12.1 类型别名模板 ===" << std::endl;
        
        Vec<int> v = {1, 2, 3};  // std::vector<int>
        StringMap<double> m;     // std::map<std::string, double>
        
        std::cout << "Type alias template demo complete" << std::endl;
    }
}

// ============================================================================
// 主函数 - 运行所有演示
// ============================================================================

int main() {
    std::cout << "===============================================" << std::endl;
    std::cout << "       C++14 现代特性教程" << std::endl;
    std::cout << "===============================================" << std::endl;
    
    // 章节 1: 泛型 Lambda
    chapter_generic_lambda::demo_generic_lambda();
    chapter_generic_lambda::demo_init_capture();
    
    // 章节 2: constexpr 扩展
    chapter_constexpr扩展::demo_constexpr_cpp14();
    chapter_constexpr扩展::demo_constexpr_lambda();
    
    // 章节 3: 变量模板
    chapter_variable_templates::demo_variable_template();
    chapter_variable_templates::demo_variadic_template();
    
    // 章节 4: 二进制字面量
    chapter_binary_literals::demo_binary_literals();
    chapter_binary_literals::demo_digit_separators();
    
    // 章节 5: deprecated
    chapter_deprecated::demo_deprecated();
    
    // 章节 6: make_unique
    chapter_make_unique::demo_make_unique();
    
    // 章节 7: exchange
    chapter_exchange::demo_exchange();
    
    // 章节 8: quoted
    chapter_quoted::demo_quoted();
    
    // 章节 9: integer_sequence
    chapter_integer_sequence::demo_integer_sequence();
    
    // 章节 10: decltype(auto)
    chapter_decltype_auto::demo_decltype_auto();
    
    // 章节 11: 更宽松的 constexpr
    chapter_relaxed_constexpr::demo_relaxed_constexpr();
    
    // 章节 12: 类型别名
    chapter_type_alias::demo_type_alias();
    
    std::cout << "\n===============================================" << std::endl;
    std::cout << "           C++14 特性演示完成!" << std::endl;
    std::cout << "===============================================" << std::endl;
    
    return 0;
}
