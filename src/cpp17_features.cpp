/**
 * =============================================================================
 * C++17 现代特性全面教程
 * =============================================================================
 * 
 * C++17 (2017) - 完善与优化
 * 核心主题: 编译期分支、结构化绑定、新的工具类型
 * 
 * 本教程涵盖:
 *   1. if constexpr        - 编译期条件分支
 *   2. 结构化绑定         - 解构 tuple/数组/结构体
 *   3. std::optional      - 可选值容器
 *   4. std::variant       - 多态值类型
 *   5. std::string_view   - 字符串视图
 *   6. inline 变量        - 头文件中的变量定义
 *   7. 折叠表达式         - 参数包展开
 *   8. constexpr lambda   - 编译期 lambda
 *   9. [[nodiscard]]      - 废弃警告属性
 *   10. std::apply        - tuple 调用函数
 *   11. std::invoke       - 统一调用语法
 *   12. std::clamp        - 限制值范围
 *   13. 类模板参数推导    - 自动推导模板参数
 * 
 * =============================================================================
 */
#include <iostream>
#include <vector>
#include <string>
#include <memory>
#include <array>
#include <tuple>
#include <variant>     // std::variant - 多态值类型
#include <optional>    // std::optional - 可选值
#include <any>         // std::any - 任意类型
#include <functional>  // std::function, std::invoke
#include <algorithm>   // std::clamp
#include <type_traits>
#include <utility>     // std::pair, std::move
#include <map>
#include <set>
#include <iomanip>
#include <span>        // C++20 span (某些编译器支持)

// ============================================================================
// 章节 1: if constexpr - 编译期条件分支
// ============================================================================
// 什么是 if constexpr?
//   - C++17 引入的编译期条件语句
//   - 与普通 if 的区别: 不满足条件的分支不会被编译
//   - 用于模板元编程，避免 SFINAE
//
// 为什么需要 if constexpr?
//   - 传统模板中，不满足条件的分支会导致编译错误
//   - 需要使用 SFINAE 或 enable_if 来"隐藏"不适用的代码
//   - if constexpr 让分支在编译期丢弃，无需 SFINAE
//
// 工作原理:
//   - 编译时计算条件
//   - false 分支的代码不会实例化 (不参与编译)
//   - 不满足条件的代码即使有语法错误也没关系
// ============================================================================
namespace chapter_if_constexpr {
    
    // 示例: 获取值 - 指针解引用，值直接返回
    // 使用 if constexpr 根据类型选择不同逻辑
    template<typename T>
    auto get_value(const T& t) {
        // std::is_pointer_v<T> 是编译期常量
        // 如果 T 是指针类型，编译 true 分支
        // 如果 T 不是指针类型，编译 false 分支
        if constexpr (std::is_pointer_v<T>) {
            return *t;  // 如果是指针，解引用
        } else {
            return t;   // 如果不是指针，直接返回
        }
    }
    
    void demo_if_constexpr() {
        std::cout << "\n=== 1.1 if constexpr ===" << std::endl;
        
        int x = 10;
        int* px = &x;
        
        // 调用时: T = int (不是指针)
        std::cout << "get_value(x) = " << get_value(x) << std::endl;
        
        // 调用时: T = int* (是指针)
        std::cout << "get_value(px) = " << get_value(px) << std::endl;
        
        // 更多示例:
        // 检查类型是否有某个成员函数
        // template<typename T>
        // void process(const T& obj) {
        //     if constexpr (requires { obj.size(); }) {
        //         std::cout << obj.size() << std::endl;
        //     } else {
        //         std::cout << "No size method" << std::endl;
        //     }
        // }
    }
}

// ============================================================================
// 章节 2: 结构化绑定 (Structured Bindings)
// ============================================================================
// 什么是结构化绑定?
//   - C++17 引入的语法，用于解构复合类型
//   - 类似 Python 的 unpacking: a, b, c = (1, 2, 3)
//   - 可以绑定到 tuple、数组、结构体等
//
// 语法: auto [var1, var2, ...] = 表达式;
// 
// 支持的类型:
//   1. std::tuple / std::pair
//   2. 数组 (固定大小)
//   3. 成员变量都是 public 的结构体/类
//   4. 支持 begin/end 的类型 (C++20)
// ============================================================================
namespace chapter_structured_bindings {
    
    void demo_basic() {
        std::cout << "\n=== 2.1 结构化绑定 ===" << std::endl;
        
        // 解构 std::tuple
        // std::make_tuple 创建 tuple
        // auto [i, d, s] 解构成三个变量
        auto tuple = std::make_tuple(1, 2.5, "hello");
        auto [i, d, s] = tuple;
        std::cout << "tuple: " << i << ", " << d << ", " << s << std::endl;
        
        // 解构 std::map (在 for 循环中)
        // for (auto& [key, value] : map) 是常见用法
        // 避免使用 it->first, it->second
        std::map<std::string, int> m = {{"one", 1}, {"two", 2}};
        for (const auto& [key, value] : m) {
            std::cout << key << ": " << value << std::endl;
        }
        
        // 解构数组
        // int arr[3] = {1, 2, 3};
        // auto [a, b, c] = arr;  // 解构成三个变量
        
        // 解构结构体 (需要所有成员 public)
        // struct Point { int x; int y; };
        // Point p{1, 2};
        // auto [px, py] = p;
    }
}

// ============================================================================
// 章节 3: std::optional - 可选值容器
// ============================================================================
// 什么是 std::optional?
//   - 表示"可能有值"的对象
//   - 类似于其他语言的 Maybe/Option 类型
//   - 解决了 C++ 中"无值"表示的问题（避免用 -1, 0, nullptr 等）
//
// 为什么需要 optional?
//   - 函数可以返回"没有有效值"的情况
//   - 替代指针表示"可选"参数
//   - 提供类型安全的"无值"表示
//
// 成员函数:
//   - has_value() / operator bool(): 是否有值
//   - value(): 获取值，如果无值抛出 std::bad_optional_access
//   - value_or(default): 获取值或默认值
//   - emplace(...): 构造新值
//   - reset(): 清除值
// ============================================================================
namespace chapter_optional {
    
    // 示例: 查找函数 - 可能找不到
    std::optional<int> find_in_vector(const std::vector<int>& v, int target) {
        for (size_t i = 0; i < v.size(); ++i) {
            if (v[i] == target) {
                return static_cast<int>(i);  // 返回索引
            }
        }
        return std::nullopt;  // 没找到
    }
    
    void demo() {
        std::cout << "\n=== 3.1 std::optional ===" << std::endl;
        
        // 创建 optional
        std::optional<int> opt1 = 42;      // 有值
        std::optional<int> opt2 = std::nullopt;  // 无值
        
        // 检查是否有值
        if (opt1) {
            std::cout << "opt1 has value: " << *opt1 << std::endl;
        }
        
        // 使用 value_or 获取值或默认值
        std::cout << "opt2: " << opt2.value_or(-1) << std::endl;
        
        // 实际使用示例
        std::vector<int> v = {1, 2, 3, 4, 5};
        auto result = find_in_vector(v, 3);
        
        if (result.has_value()) {
            std::cout << "Found at index: " << *result << std::endl;
        } else {
            std::cout << "Not found" << std::endl;
        }
        
        // optional 作为函数参数
        // void process(std::optional<int> opt) {
        //     if (opt) do_something(*opt);
        //     else do_default();
        // }
    }
}

// ============================================================================
// 章节 4: std::variant - 多态值类型 (Tagged Union)
// ============================================================================
// 什么是 std::variant?
//   - 类型安全的联合体 (union)
//   - 可以存储多种类型中的某一种
//   - 类似其他语言的 Sum Type
//
// 为什么需要 variant?
//   - C 的 union 不能存储非 POD 类型
//   - union 不知道当前存储的是什么类型
//   - variant 记录当前类型，安全访问
//
// 成员函数:
//   - index(): 返回当前类型的索引
//   - holds_alternative<T>(): 检查是否是某类型
//   - std::get<T>(v): 获取值（类型必须匹配）
//   - std::get_if<T>(v): 安全获取（返回指针）
//   - std::visit(v, func): 对值调用函数
// ============================================================================
namespace chapter_variant {
    
    // 示例: 错误类型或值
    // 可以是 int（错误码）、double（计算结果）、string（错误消息）
    using Result = std::variant<int, double, std::string>;
    
    void process_result(const Result& r) {
        // 使用 std::visit 访问
        // lambda 接受不同类型的参数
        std::visit([](auto&& arg) {
            using T = std::decay_t<decltype(arg)>;
            if constexpr (std::is_same_v<T, int>) {
                std::cout << "Error code: " << arg << std::endl;
            } else if constexpr (std::is_same_v<T, double>) {
                std::cout << "Result: " << arg << std::endl;
            } else if constexpr (std::is_same_v<T, std::string>) {
                std::cout << "Error message: " << arg << std::endl;
            }
        }, r);
    }
    
    void demo() {
        std::cout << "\n=== 4.1 std::variant ===" << std::endl;
        
        std::variant<int, double, std::string> v;
        
        // 赋值不同的类型
        v = 42;
        std::cout << "int: " << std::get<int>(v) << std::endl;
        
        v = 3.14;
        std::cout << "double: " << std::get<double>(v) << std::endl;
        
        v = "hello";
        std::cout << "string: " << std::get<std::string>(v) << std::endl;
        
        // 使用 std::visit - 一次性处理所有可能类型
        // 常见用法: 定义一个 lambda 或函数对象
        std::visit([](auto&& arg) { 
            std::cout << "visit: " << arg << std::endl; 
        }, v);
        
        // 检查类型
        if (std::holds_alternative<std::string>(v)) {
            std::cout << "Current is string" << std::endl;
        }
        
        // 获取当前索引
        std::cout << "Index: " << v.index() << std::endl;
    }
}

// ============================================================================
// 章节 5: std::string_view - 字符串视图
// ============================================================================
// 什么是 std::string_view?
//   - 轻量级字符串引用（不拥有数据）
//   - 只存储指针和长度，不分配内存
//   - 类似 Python 的字符串切片
//
// 为什么需要 string_view?
//   - 避免字符串拷贝（尤其在函数参数中）
//   - 可以引用 string、char[]、C 字符串的任何子串
//   - 提高性能，减少内存分配
//
// 注意事项:
//   - string_view 不保证 null 终止
//   - string_view 指向的字符串必须有效
//   - 不要让 string_view 跨越函数作用域
// ============================================================================
namespace chapter_string_view {
    
    // 使用 string_view 作为函数参数
    // 优点: 可以接收 string、char*、字符串字面量
    // 注意: 函数内部不应存储 string_view（因为引用的数据可能失效）
    void process_string(std::string_view sv) {
        std::cout << "Processing: " << sv << std::endl;
        std::cout << "Length: " << sv.length() << std::endl;
        std::cout << "First char: " << sv.front() << std::endl;
    }
    
    void demo() {
        std::cout << "\n=== 5.1 std::string_view ===" << std::endl;
        
        // 从 std::string 创建
        std::string str = "Hello, World!";
        std::string_view sv(str.c_str(), 5);  // 前 5 个字符
        std::cout << "sv: " << sv << ", length: " << sv.length() << std::endl;
        
        // 从 C 字符串创建
        const char* cstr = "Hello";
        std::string_view sv2(cstr);  // 自动推断长度
        
        // 使用 string_view 参数
        process_string(str);       // string -> string_view
        process_string("literal"); // 字面量 -> string_view
        
        // 字符串操作
        std::string_view sv3 = "Hello World";
        auto sub = sv3.substr(0, 5);  // 切片
        std::cout << "sub: " << sub << std::endl;
        
        // 查找
        auto pos = sv3.find("World");
        if (pos != std::string_view::npos) {
            std::cout << "Found at " << pos << std::endl;
        }
        
        // string_view vs string:
        // - string: 拥有数据，可修改
        // - string_view: 不拥有数据，只读
        // - 性能: string_view 避免拷贝
    }
}

// ============================================================================
// 章节 6: std::span (C++20 特性，移动到 cpp20_features.cpp)
// ============================================================================
// 注意: std::span 是 C++20 特性，完整实现在 C++20 教程中
// 简要说明:
//   - std::span 是指向连续数据的轻量级视图
//   - 可以接收 vector、array、普通数组
//   - 分为只读 (span<const T>) 和可写 (span<T>)
// ============================================================================
// namespace chapter_span {
//     void process_data(std::span<int> data) {
//         std::cout << "Processing: ";
//         for (int x : data) std::cout << x << " ";
//         std::cout << std::endl;
//     }
//     void demo() {
//         std::cout << "\n=== 6.1 std::span ===" << std::endl;
//         std::vector<int> v = {1, 2, 3, 4, 5};
//         process_data(v);
//         int arr[] = {10, 20, 30};
//         process_data(arr);
//     }
// }

// ============================================================================
// 章节 7: inline 变量 (C++17)
// ============================================================================
// 什么是 inline 变量?
//   - C++17 允许在头文件中定义变量（之前只有 inline 函数）
//   - 解决"多个翻译单元重复定义全局变量"的问题
//   - 类似 inline 函数：只实例化一次
//
// 为什么需要 inline 变量?
//   - 之前: 头文件中的全局变量需要 extern 声明
//   - 头文件定义的 static 变量每个 .cpp 都有独立副本
//   - inline 变量保证只有一个实例
// ============================================================================
namespace chapter_inline {
    
    // inline 变量 - 可以在头文件中定义
    // 相当于 C++11 的 constexpr 变量的行为
    inline int shared_value = 42;
    
    // 类的 static 成员变量也可以 inline
    class MyClass {
    public:
        // inline static 可以在类内直接初始化
        inline static int value = 100;
        
        // const 成员现在也可以内联
        // (C++17 之前需要 out-of-line 定义)
    };
    
    void demo() {
        std::cout << "\n=== 7.1 inline 变量 ===" << std::endl;
        
        // inline 变量可以正常使用
        std::cout << "shared: " << shared_value << std::endl;
        std::cout << "MyClass::value: " << MyClass::value << std::endl;
        
        // inline 的使用场景:
        // - 模板库中的全局配置
        // - 单例模式（简化版）
        // - 类的静态成员常量
    }
}

// ============================================================================
// 章节 8: 折叠表达式 (Fold Expressions)
// ============================================================================
// 什么是折叠表达式?
//   - C++17 引入的参数包展开语法
//   - 用于在模板中展开参数包
//   - 大大简化了可变参数模板的编写
//
// 语法形式:
//   - (pack op ...)        一元右折叠
//   - (... op pack)       一元左折叠
//   - (pack op ... op e)  二元右折叠
//   - (e op ... op pack)  二元左折叠
//
// 常用操作符:
//   - + - * / % ^ & | << >>
//   - == != < > <= >=
//   - && || , (逗号)
// ============================================================================
namespace chapter_fold {
    
    // 使用折叠表达式简化打印
    // 展开为: (std::cout << args1 << " ") << args2 << " " ...
    // 二元左折叠: (((cout << a) << b) << c) ...
    template<typename... Args>
    void print(Args&&... args) {
        // 逗号运算符折叠: (expr1, expr2, expr3) 从左到右执行
        // ((std::cout << args1 << " "), (std::cout << args2 << " "), ...)
        ((std::cout << args << " "), ...);
        std::cout << std::endl;
    }
    
    // 使用 + 进行求和
    // 左折叠: ((1 + 2) + 3) + 4 + 5 = 15
    template<typename... Args>
    auto fold_sum(Args... args) {
        return (... + args);  // 一元左折叠
    }
    
    // 使用 || 进行短路逻辑
    template<typename... Args>
    bool any_of(Args... args) {
        return (... || args);  // 如果任一为 true，结果为 true
    }
    
    // 使用 && 检查所有条件
    template<typename... Args>
    bool all_of(Args... args) {
        return (args && ...);
    }
    
    // 二元折叠示例 - 使用参数包
    template<typename T, typename... Args>
    auto multiply_all(T init, Args... args) {
        return (init * ... * args);  // 二元左折叠
    }
    
    void demo() {
        std::cout << "\n=== 8.1 折叠表达式 ===" << std::endl;
        
        print(1, 2, 3, 4, 5);
        std::cout << "sum: " << fold_sum(1, 2, 3, 4, 5) << std::endl;
        
        std::cout << "any_of: " << any_of(false, false, true) << std::endl;
        std::cout << "all_of: " << all_of(true, true, true, false) << std::endl;
        
        std::cout << "multiply: " << multiply_all(1, 2, 3, 4) << std::endl;
    }
}

// ============================================================================
// 章节 9: constexpr lambda (C++17)
// ============================================================================
// 什么是 constexpr lambda?
//   - C++17 允许 lambda 表达式作为 constexpr 函数使用
//   - lambda 可以在编译期求值
//   - 简化了编译期计算
//
// 限制:
//   - lambda 体内不能使用非 constexpr 的操作
//   - C++20 进一步放宽了 constexpr lambda 的限制
// ============================================================================
namespace chapter_constexpr_lambda {
    
    void demo() {
        std::cout << "\n=== 9.1 constexpr lambda ===" << std::endl;
        
        // constexpr lambda - 在编译期求值
        constexpr auto square = [](int x) { 
            return x * x; 
        };
        
        // static_assert 验证编译期计算
        static_assert(square(5) == 25);
        static_assert(square(10) == 100);
        
        // 也可以在运行时使用
        std::cout << "square(7) = " << square(7) << std::endl;
        
        // 使用 constexpr lambda 创建数组
        // 编译期常量作为数组大小
        constexpr auto cube = [](int x) { return x * x * x; };
        int arr[cube(2)] = {};  // 大小为 8
        std::cout << "Array size: " << sizeof(arr) / sizeof(arr[0]) << std::endl;
    }
}

// ============================================================================
// 章节 10: 属性 (Attributes)
// ============================================================================
// 什么是属性?
//   - 给编译器提供额外信息的语法
//   - 用于优化、警告控制、代码文档等
//
// 常用属性:
//   - [[nodiscard]]: 警告未使用返回值
//   - [[maybe_unused]]: 抑制未使用警告
//   - [[deprecated]]: 标记废弃
//   - [[likely]]/[[unlikely]]: 分支预测提示 (C++20)
//   - [[noexcept]]: 异常规范 (C++11)
// ============================================================================
namespace chapter_attributes {
    
    // [[nodiscard]]: 警告调用者必须使用返回值
    // 如果忽略返回值，编译器会发出警告
    // 常用于错误检查函数、资源获取等
    [[nodiscard]] int important() { 
        return 100; 
    }
    
    // [[deprecated]]: 标记为废弃
    // 使用时会收到警告，建议迁移
    [[deprecated("Use new_function instead")]]
    void old_function() {}
    
    // [[maybe_unused]]: 抑制未使用变量警告
    // 在某些情况下变量可能未使用，但这是正常的
    
    void demo() {
        std::cout << "\n=== 10.1 属性 ===" << std::endl;
        
        // [[maybe_unused]] 抑制警告
        [[maybe_unused]] int x = 10;
        
        // 调用 nodiscard 函数
        // 如果不使用返回值会有警告
        std::cout << "important(): " << important() << std::endl;
        
        // 调用 deprecated 函数会有警告
        // old_function();
    }
}

// ============================================================================
// 章节 11: std::apply - 将 tuple 作为参数调用函数
// ============================================================================
// 什么是 std::apply?
//   - 将 tuple 的元素解包作为函数参数
//   - 类似 Python 的 *args 解包
//
// 语法: std::apply(func, tuple)
//   - func: 可调用对象
//   - tuple: 参数元组
// ============================================================================
namespace chapter_apply {
    
    void print_three(int a, int b, int c) {
        std::cout << a << ", " << b << ", " << c << std::endl;
    }
    
    void demo() {
        std::cout << "\n=== 11.1 std::apply ===" << std::endl;
        
        // 创建 tuple
        auto t = std::make_tuple(1, 2, 3);
        
        // 使用 apply 调用函数
        // 相当于: print_three(1, 2, 3)
        std::apply(print_three, t);
        
        // 也可以用于 lambda
        auto add = [](int a, int b, int c) { return a + b + c; };
        int result = std::apply(add, t);
        std::cout << "Sum: " << result << std::endl;
    }
}

// ============================================================================
// 章节 12: std::invoke - 统一调用语法
// ============================================================================
// 什么是 std::invoke?
//   - C++17 引入的统一调用接口
//   - 可以调用普通函数、成员函数、函数对象
//   - 统一了不同可调用对象的调用语法
//
// 为什么需要 invoke?
//   - 成员函数需要使用 .* 或 ->* 运算符
//   - std::invoke 提供统一语法
//   - 用于需要存储可调用对象的场景
// ============================================================================
namespace chapter_invoke {
    
    struct Foo {
        int member = 42;
        
        // 成员函数
        int method(int x) { 
            return member + x; 
        }
    };
    
    // 普通函数
    int free_function(int x) { 
        return x * 2; 
    }
    
    void demo() {
        std::cout << "\n=== 12.1 std::invoke ===" << std::endl;
        
        Foo f;
        
        // 调用成员变量
        std::cout << "invoke(member): " << std::invoke(&Foo::member, f) << std::endl;
        
        // 调用成员函数
        std::cout << "invoke(method): " << std::invoke(&Foo::method, f, 8) << std::endl;
        
        // 调用普通函数
        std::cout << "invoke(free_function): " << std::invoke(free_function, 21) << std::endl;
        
        // 使用 lambda
        auto lambda = [](int a, int b) { return a + b; };
        std::cout << "invoke(lambda): " << std::invoke(lambda, 3, 4) << std::endl;
        
        // std::invoke 的实际用途:
        // - 在容器中存储不同类型的可调用对象
        // - 泛型代码中统一调用
    }
}

// ============================================================================
// 章节 13: std::clamp - 限制值范围
// ============================================================================
// 什么是 std::clamp?
//   - 将值限制在 [min, max] 范围内
//   - 类似其他语言的 clamp/bound/clip 函数
//   
// 语法: std::clamp(value, min, max)
//   - 如果 value < min，返回 min
//   - 如果 value > max，返回 max
//   - 否则返回 value
// ============================================================================
namespace chapter_clamp {
    
    void demo() {
        std::cout << "\n=== 13.1 std::clamp ===" << std::endl;
        
        // 正常范围
        std::cout << "clamp(5, 0, 10): " << std::clamp(5, 0, 10) << std::endl;
        
        // 低于最小值
        std::cout << "clamp(-5, 0, 10): " << std::clamp(-5, 0, 10) << std::endl;
        
        // 高于最大值
        std::cout << "clamp(15, 0, 10): " << std::clamp(15, 0, 10) << std::endl;
        
        // clamp 在颜色计算中的应用
        // int r = std::clamp(red_value, 0, 255);
        
        // clamp 在游戏开发中的应用
        // float health = std::clamp(current_health, 0.0f, max_health);
    }
}

// ============================================================================
// 章节 14: 类模板参数推导 (Class Template Argument Deduction)
// ============================================================================
// 什么是 CTAD?
//   - C++17 允许编译器自动推导模板参数
//   - 不需要显式指定类型
//   - 类似函数模板参数推导
//
// 推导规则:
//   - 构造函数参数推导出模板参数
//   - 可以添加推导指南 (deduction guide) 自定义推导
// ============================================================================
namespace chapter_deduction {
    
    void demo() {
        std::cout << "\n=== 14.1 类模板参数推导 ===" << std::endl;
        
        // C++17 之前需要指定类型
        // std::pair<int, double> p(1, 2.0);
        // std::tuple<int, double, const char*> t(1, 2.0, "hello");
        
        // C++17 自动推导
        std::pair p(1, 2.0);      // pair<int, double>
        std::tuple t(1, 2.0, "hello");  // tuple<int, double, const char*>
        std::vector v = {1, 2, 3};  // vector<int>
        
        std::cout << "pair: " << p.first << ", " << p.second << std::endl;
        std::cout << "tuple: " << std::get<0>(t) << ", " << std::get<1>(t) << std::endl;
        
        // 智能指针推导 (C++17)
        // auto sp = std::shared_ptr(new Resource()); // 不推荐
        auto sp = std::make_shared<int>(42);  // 推荐
        
        // 容器推导
        std::vector sv = std::vector<std::string>{"a", "b"};
    }
}

// ============================================================================
// 主函数
// ============================================================================
int main() {
    std::cout << "===============================================" << std::endl;
    std::cout << "       C++17 现代特性教程" << std::endl;
    std::cout << "===============================================" << std::endl;
    
    chapter_if_constexpr::demo_if_constexpr();
    chapter_structured_bindings::demo_basic();
    chapter_optional::demo();
    chapter_variant::demo();
    chapter_string_view::demo();
    // chapter_span::demo();  // C++20 特性
    chapter_inline::demo();
    chapter_fold::demo();
    chapter_constexpr_lambda::demo();
    chapter_attributes::demo();
    chapter_apply::demo();
    chapter_invoke::demo();
    chapter_clamp::demo();
    chapter_deduction::demo();
    
    std::cout << "\n===============================================" << std::endl;
    std::cout << "           C++17 特性演示完成!" << std::endl;
    std::cout << "===============================================" << std::endl;
    return 0;
}
