/**
 * =============================================================================
 * C++20 现代特性全面教程
 * =============================================================================
 * 
 * C++20 (2020) - 范式升级
 * 核心主题: 概念(Concepts)、 Ranges、 协程、 模块系统
 * 这是现代 C++ 史上最重要的更新之一
 * 
 * 本教程涵盖:
 *   1. Concepts (概念)     - 模板约束的革命，让模板错误信息更清晰
 *   2. Ranges (范围)      - 算法的新抽象，数据处理像管道一样组合
 *   3. std::span           - 轻量级数组视图，非拥有性引用
 *   4. 三路比较 (<=>)      - 一次比较返回所有关系
 *   5. std::format        - 类型安全的格式化，类似 Python f-string
 *   6. std::jthread       - 可取消的线程，析构时自动join
 *   7. std::stop_token    - 线程停止请求机制
 *   8. consteval          - 强制编译期求值
 *   9. [[likely/unlikely]]- 分支预测提示
 *   10. 模块系统          - 新的代码组织方式
 * 
 * =============================================================================
 */

#include <iostream>
#include <vector>
#include <string>
#include <memory>
#include <array>
#include <tuple>
#include <variant>
#include <optional>
#include <algorithm>
#include <numeric>
#include <ranges>     // C++20 Ranges 库 - 提供范围和视图
#include <span>       // C++20 轻量级数组视图
#include <concepts>   // C++20 概念库 - 模板约束
#include <compare>    // C++20 三路比较支持
#include <format>     // C++20 格式化库
#include <chrono>     // 时间库
#include <thread>     // 线程库
#include <stop_token> // C++20 停止令牌 - 用于线程取消
#include <functional> // 函数对象
#include <iterator>   // 迭代器库
#include <type_traits>// 类型特征
#include <utility>    // 工具函数
#include <map>        // 映射容器
#include <set>        // 集合容器
#include <list>       // 链表容器
#include <deque>      // 双端队列
#include <iomanip>    // I/O 格式化
#include <cassert>    // 断言

// ============================================================================
// 章节 1: Concepts (概念) - 模板约束的革命
// ============================================================================
// 宏观设计: 就像"质量检验标准"——告诉编译器什么类型可以用这个函数
//          替代 SFINAE 和 enable_if 的复杂写法
// 底层原理: 编译期谓词，可组合，可继承
// HPC 考量: 编译期检查，失败信息清晰，零运行时开销
//
// 什么是 Concepts?
//   - Concepts 是编译期的类型约束，用于限制模板参数
//   - 相比 SFINAE/enable_if，概念更易读、易写、易理解
//   - C++20 引入了 concept 关键字和 requires 子句
//
// 常见标准库概念:
//   - std::same_as<T, U>           : T 和 U 类型相同
//   - std::convertible_to<T, U>    : T 可转换为 U
//   - std::integral<T>             : T 是整数类型
//   - std::floating_point<T>       : T 是浮点类型
//   - std::movable<T>              : T 可移动
//   - std::copyable<T>             : T 可拷贝
//   - std::input_range<T>          : T 是输入范围
//   - std::ranges::range<T>       : T 是范围（有 begin/end）
// ============================================================================

namespace chapter_concepts {
    
    // 方式一: 使用 concept 关键字定义概念
    // concept 关键字用于定义编译期谓词
    // 语法: concept 名称 = 约束表达式;
    //
    // Numeric 概念: 检查类型 T 是否是数值类型（整数或浮点）
    // std::integral<T> 是标准库概念，检查 T 是否是整数类型
    // std::floating_point<T> 是标准库概念，检查 T 是否是浮点类型
    // || 运算符表示"或" - 只要满足任一条件即可
    template<typename T>
    concept Numeric = std::integral<T> || std::floating_point<T>;
    
    // Addable 概念: 检查类型 T 是否支持 + 运算
    // requires 表达式是概念的核心语法
    // 形式: requires { 表达式; 表达式; ... }
    // 如果所有表达式都有效，则概念为 true
    template<typename T>
    concept Addable = requires(T a, T b) {
        a + b;  // 检查 a + b 是否有效
    };
    
    // Container 概念: 检查类型 T 是否是容器（有 begin/end）
    // std::ranges::begin(t) 和 std::ranges::end(t) 是范围库的自由函数
    // 它们可以智能地调用容器的成员函数或全局函数
    template<typename T>
    concept Container = requires(T t) {
        std::ranges::begin(t);  // 检查是否有 begin()
        std::ranges::end(t);    // 检查是否有 end()
    };
    
    // 使用 concept 约束模板函数
    // 语法: template<concept_name T>
    // 这样只有满足 Numeric 概念的类型才能使用这个函数
    // 编译器会给出清晰的错误信息，而不是神秘的模板错误
    template<Numeric T>
    T add(T a, T b) {
        return a + b;
    }
    
    // Container 概念的用法示例
    // std::ranges::range_value_t<C> 获取范围的元素类型
    // 例如: vector<int> 的 range_value_t 是 int
    template<Container C>
    typename std::ranges::range_value_t<C> sum_container(const C& c) {
        using value_t = std::ranges::range_value_t<C>;
        value_t result = value_t{};
        for (const auto& elem : c) {
            result += elem;
        }
        return result;
    }
    
    // 方式二: 使用 requires 子句 (requires clause)
    // 语法: template<typename T> requires 约束表达式
    // 这种方式更灵活，可以在函数级别添加约束
    // std::is_integral_v<T> 是 std::is_integral<T>::value 的缩写
    // std::is_floating_point_v<T> 同理
    template<typename T>
    requires std::is_integral_v<T> || std::is_floating_point_v<T>
    T multiply(T a, T b) {
        return a * b;
    }
    
    // 方式三: 在函数参数中使用 concept
    // 语法: void f(T param) 其中 T 满足某个 concept
    // std::ranges::input_range 表示输入范围（可以遍历）
    // std::ranges::range 更加通用（只需 begin/end）
    template<std::ranges::input_range R>
    requires std::ranges::range<R>
    auto range_to_vector(const R& r) {
        using value_t = std::ranges::range_value_t<R>;
        return std::vector<value_t>(std::ranges::begin(r), std::ranges::end(r));
    }
    
    void demo_concepts() {
        std::cout << "\n=== 1.1 Concepts 基础 ===" << std::endl;
        
        // 使用概念约束的函数
        // 编译器会根据参数类型自动选择合适的函数
        // 如果参数不满足概念约束，会在编译时报错
        std::cout << "add(3, 4): " << add(3, 4) << std::endl;           // int 满足 Numeric
        std::cout << "add(3.14, 2.86): " << add(3.14, 2.86) << std::endl; // double 满足 Numeric
        std::cout << "multiply(5, 6): " << multiply(5, 6) << std::endl;  // int 满足 is_integral
        
        // 容器概念 - 可以接收任何有 begin/end 的类型
        std::vector<int> v = {1, 2, 3, 4, 5};
        std::cout << "sum_container(v): " << sum_container(v) << std::endl;
        
        // 转换为 vector - 使用 ranges 的算法
        auto result = range_to_vector(v);
        std::cout << "range_to_vector size: " << result.size() << std::endl;
    }
    
    // 概念组合 - 就像乐高积木，可以组合出更复杂的概念
    // 语法: concept A = B<T> && C<T> (并且关系)
    //       concept A = B<T> || C<T> (或者关系)
    //
    // NumericContainer: 既是容器，又是数值容器的类型
    // Container<T> 检查 T 有 begin/end
    // Numeric<std::ranges::range_value_t<T>> 检查元素类型是数值
    template<typename T>
    concept NumericContainer = Container<T> && Numeric<std::ranges::range_value_t<T>>;
    
    // 使用组合概念约束
    template<NumericContainer C>
    auto sum_numeric_container(const C& c) {
        using value_t = std::ranges::range_value_t<C>;
        value_t result = value_t{};
        for (const auto& elem : c) {
            result += elem;
        }
        return result;
    }
    
    void demo_concept_composition() {
        std::cout << "\n=== 1.2 概念组合 ===" << std::endl;
        
        std::vector<int> v = {1, 2, 3, 4, 5};
        std::cout << "sum_numeric_container: " << sum_numeric_container(v) << std::endl;
        
        // std::list<double> lst = {1.1, 2.2, 3.3};
        // std::cout << "sum_numeric_container: " << sum_numeric_container(lst) << std::endl;
    }
    
    // 标准库概念示例 - C++20 提供大量预定义概念
    // 这些概念定义在 <concepts> 头文件中
    void demo_std_concepts() {
        std::cout << "\n=== 1.3 标准库概念 ===" << std::endl;
        
        // std::same_as<T, U> - 检查两个类型是否相同
        // static_assert 在编译时断言，如果条件为 false 则编译失败
        static_assert(std::same_as<int, int>);      // true
        static_assert(!std::same_as<int, double>); // false
        
        // std::convertible_to<T, U> - 检查 T 是否可以转换为 U
        static_assert(std::convertible_to<int, double>); // int 可以转 double
        
        // std::integral<T> - 检查 T 是否是整数类型
        // 包括: bool, char, short, int, long, unsigned 等
        static_assert(std::integral<int>);       // true
        static_assert(!std::integral<double>);   // false
        
        // std::floating_point<T> - 检查 T 是否是浮点类型
        // 包括: float, double, long double
        static_assert(std::floating_point<double>); // true
        
        // std::movable<T> - 检查 T 是否可移动
        // 要求: std::move constructible + std::assignable from T
        static_assert(std::movable<std::vector<int>>); // vector 可移动
        
        std::cout << "Standard concepts validated!" << std::endl;
    }
}

// ============================================================================
// 章节 2: Ranges (范围) - 算法的新抽象
// ============================================================================
// 宏观设计: 就像"智能流水线"——把数据处理变成可组合的管道
// 底层原理: 视图是惰性的，不创建中间容器
// HPC 考量: 零拷贝，惰性求值，优化后与手写循环等价
//
// 什么是 Ranges?
//   - Ranges 是 C++20 引入的库，提供范围和视图的统一抽象
//   - 范围 (Range): 任何有 begin() 和 end() 的对象
//   - 视图 (View): 轻量级的范围，不拥有数据，惰性求值
//
// 核心优势:
//   1. 更直观的 API - 直接对范围操作，无需传递 begin/end
//   2. 管道语法 - 用 | 操作符组合转换
//   3. 惰性求值 - 视图不立即计算，按需生成元素
//   4. 可组合 - 多个适配器可以串联
//
// 常用视图适配器 (Range Adaptors):
//   - std::views::filter(pred)  - 过滤，满足条件的元素
//   - std::views::transform(func) - 转换，对每个元素应用函数
//   - std::views::take(n)      - 取前 n 个元素
//   - std::views::drop(n)      - 跳过前 n 个元素
//   - std::views::reverse      - 反转
//   - std::views::split(delimiter) - 按分隔符分割
//   - std::views::join         - 扁平化嵌套范围
//   - std::views::iota(start, end) - 生成整数序列
//   - std::views::all          - 将容器转为范围
//
// 常用范围算法:
//   - std::ranges::find/ranges::find_if
//   - std::ranges::all_of/any_of/none_of
//   - std::ranges::sort
//   - std::ranges::transform (算法版本)
// ============================================================================

namespace chapter_ranges {
    
    void demo_range_adaptors() {
        std::cout << "\n=== 2.1 Range 适配器 ===" << std::endl;
        
        std::vector<int> v = {1, 2, 3, 4, 5, 6, 7, 8, 9, 10};
        
        // filter - 过滤元素
        // 语法: 范围 | std::views::filter(谓词)
        // 创建一个视图，只包含满足谓词的元素
        // 谓词: 返回 bool 的可调用对象
        auto is_even = [](int x) { return x % 2 == 0; };
        auto filtered = v | std::views::filter(is_even);
        
        std::cout << "Even numbers: ";
        for (int x : filtered) {
            std::cout << x << " ";
        }
        std::cout << std::endl;
        
        // transform - 转换元素
        // 语法: 范围 | std::views::transform(函数)
        // 创建一个视图，对每个元素应用函数
        // 这是函数式编程中的 map 操作
        auto doubled = v | std::views::transform([](int x) { return x * 2; });
        std::cout << "Doubled: ";
        for (int x : doubled) {
            std::cout << x << " ";
        }
        std::cout << std::endl;
        
        // 组合管道 - 用 | 连接多个适配器
        // 语法: range | adaptor1 | adaptor2 | ...
        // 从左到右依次应用，就像 Unix 管道
        // 这里: 先过滤偶数，再对每个偶数求平方
        auto pipeline = v 
            | std::views::filter(is_even)           // 第一步: 过滤偶数
            | std::views::transform([](int x) { return x * x; }); // 第二步: 平方
        
        std::cout << "Even -> square: ";
        for (int x : pipeline) {
            std::cout << x << " ";
        }
        std::cout << std::endl;
    }
    
    void demo_range_operations() {
        std::cout << "\n=== 2.2 Range 操作 ===" << std::endl;
        
        std::vector<int> v = {5, 2, 8, 1, 9, 3};
        
        // take - 取前 n 个元素
        // 语法: 范围 | std::views::take(n)
        // 创建一个只包含前 n 个元素的视图
        auto first3 = v | std::views::take(3);
        std::cout << "Take 3: ";
        for (int x : first3) std::cout << x << " ";
        std::cout << std::endl;
        
        // drop - 跳过前 n 个元素
        // 语法: 范围 | std::views::drop(n)
        // 创建一个跳过前 n 个元素的视图
        auto skip2 = v | std::views::drop(2);
        std::cout << "Drop 2: ";
        for (int x : skip2) std::cout << x << " ";
        std::cout << std::endl;
        
        // reverse - 反转
        // 语法: 范围 | std::views::reverse
        // 创建一个反转顺序的视图
        // 注意: reverse 需要随机访问迭代器，所以不是所有容器都支持
        auto reversed = v | std::views::reverse;
        std::cout << "Reverse: ";
        for (int x : reversed) std::cout << x << " ";
        std::cout << std::endl;
        
        // all_of, any_of, none_of - 范围版的逻辑判断
        // std::ranges::all_of(range, pred) - 是否所有元素都满足 pred
        // std::ranges::any_of(range, pred) - 是否有任意元素满足 pred
        // std::ranges::none_of(range, pred) - 是否所有元素都不满足 pred
        std::cout << "All even: " << std::ranges::all_of(v, [](int x) { return x % 2 == 0; }) << std::endl;
        std::cout << "Any > 5: " << std::ranges::any_of(v, [](int x) { return x > 5; }) << std::endl;
        std::cout << "None negative: " << std::ranges::none_of(v, [](int x) { return x < 0; }) << std::endl;
        
        // find - 查找元素
        // std::ranges::find(range, value) - 查找第一个等于 value 的元素
        // std::ranges::find_if(range, pred) - 查找第一个满足 pred 的元素
        auto it = std::ranges::find(v, 8);
        if (it != v.end()) {
            std::cout << "Found 8 at position: " << std::distance(v.begin(), it) << std::endl;
        }
    }
    
    void demo_iota() {
        std::cout << "\n=== 2.3 std::ranges::iota ===" << std::endl;
        
        // std::views::iota - 生成整数序列
        // 语法: std::views::iota(start, end) - 从 start 到 end-1
        //       std::views::iota(start)       - 从 start 开始的无限序列
        // iota 在希腊语中是 "iota" (ι)，表示微小增量
        // 类似 Python 的 range() 或 Rust 的 iter::step_by()
        
        // 生成序列 [1, 2, 3, ..., 9]
        auto seq = std::views::iota(1, 10);  // 1 到 9
        
        std::cout << "iota(1, 10): ";
        for (int x : seq) {
            std::cout << x << " ";
        }
        std::cout << std::endl;
        
        // 无限序列 - 配合 take 使用
        // iota(0) 生成 [0, 1, 2, 3, ...] 无限序列
        // take(10) 只取前 10 个
        // 这是典型的惰性求值: 无限序列也不会占用无限内存
        auto infinite = std::views::iota(0) | std::views::take(10);
        std::cout << "Infinite (first 10): ";
        for (size_t x : infinite) {
            std::cout << x << " ";
        }
        std::cout << std::endl;
    }
    
    void demo_split_join() {
        std::cout << "\n=== 2.4 Split 和 Join ===" << std::endl;
        
        std::string s = "hello,world,test,data";
        
        // split - 按分隔符分割
        // 语法: 范围 | std::views::split(分隔符)
        // 返回一个视图，每个元素是分割后的子字符串
        // 这是一个复杂操作，返回嵌套视图
        auto words = s | std::views::split(',');
        std::cout << "Split by comma: ";
        for (auto word : words) {
            // word 是一个视图，需要转换为字符串
            // 从视图构造字符串: 迭代器对构造
            std::string w(word.begin(), word.end());
            std::cout << w << "|";
        }
        std::cout << std::endl;
        
        // join - 扁平化嵌套范围
        // 语法: 嵌套范围 | std::views::join
        // 将 [[1,2], [3,4], [5,6]] 转为 [1,2,3,4,5,6]
        // 这相当于函数式编程中的 flatten 操作
        std::vector<std::vector<int>> nested = {{1,2}, {3,4}, {5,6}};
        auto flattened = nested | std::views::join;
        std::cout << "Join nested: ";
        for (int x : flattened) {
            std::cout << x << " ";
        }
        std::cout << std::endl;
    }
    
    // C++23 特性: ranges::to (C++20 没有，这是 C++23)
    // void demo_to() {
    //     // std::ranges::to<std::vector>() 将视图转为容器
    //     // C++20 没有这个功能，C++23 才添加
    //     auto v = std::views::iota(1, 10) | std::ranges::to<std::vector>();
    // }
}

// ============================================================================
// 章节 3: std::span - 非拥有性数组视图
// ============================================================================
// 什么是 std::span?
//   - span 是指向连续存储的轻量级视图，不拥有数据
//   - 类似指针+大小的组合，但更安全、更易用
//   - C++20 正式纳入标准 (之前是 GSL 中的非标准库)
//
// 为什么需要 span?
//   - 传统上，函数接收数组需要使用指针+大小或容器引用
//   - 指针无法表达长度，容器引用限制了具体类型
//   - span 可以接收任何连续存储: vector, array, 普通数组
//
// span 的特点:
//   - 非拥有性: 不管理内存，不负责释放
//   - 固定大小或动态大小: std::span<T, N> 或 std::span<T>
//   - 只读或可写: std::span<const T> 或 std::span<T>
//   - 不支持空终止: 不是 C 字符串
//
// span vs 其他方案:
//   - void f(T* p, size_t n)    : 裸指针，不安全
//   - void f(const vector<T>& v): 必须传容器
//   - void f(span<const T> s)    : 通用，可以接受任何连续存储
// ============================================================================

namespace chapter_span {
    
    // 使用 span 作为函数参数
    // 优点: 可以接收 vector, array, 普通数组, 甚至是 std::string_view
    // 注意: span<const T> 表示只读，span<T> 表示可写
    void process_data(std::span<const int> data) {
        std::cout << "Processing " << data.size() << " elements: ";
        for (int x : data) std::cout << x << " ";
        std::cout << std::endl;
    }
    
    void demo_span() {
        std::cout << "\n=== 3.1 std::span ===" << std::endl;
        
        // 从 vector 创建 span
        std::vector<int> v = {1, 2, 3, 4, 5};
        process_data(v);  // vector 自动转为 span<const int>
        
        // 从普通数组创建 span
        int arr[] = {10, 20, 30};
        process_data(arr);  // 数组自动转为 span<const int>
        
        // 静态大小 span - 编译时知道大小
        // std::span<int, 5> 表示固定 5 个元素
        std::span<int, 5> sp(v.data(), v.size());
        
        // subspan - 获取子视图
        // 语法: span.subspan(offset, count)
        // offset: 起始位置，count: 元素个数
        // 如果 count 省略，则到末尾
        auto sub = sp.subspan(1, 3);  // 从位置 1 开始，取 3 个元素
        std::cout << "Subspan: ";
        for (int x : sub) std::cout << x << " ";
        std::cout << std::endl;
        
        // span 的大小和边界检查
        // span 提供 size() 方法获取元素个数
        // span 提供 data() 方法获取原始指针
        // 注意: 默认不进行边界检查，可使用 .at() 进行检查
    }
}

// ============================================================================
// 章节 4: 三路比较 (Spaceship Operator) - <=>
// ============================================================================
// 什么是三路比较?
//   - <=> 操作符称为"宇宙飞船"操作符，返回三态比较结果
//   - 可以一次性获取小于、等于、大于三种关系
//   - 源自 ALGOL 68 语言，C++20 引入
//
// 为什么需要三路比较?
//   - 传统上，要比较两个对象需要多个操作符: <, <=, >, >=
//   - 三路比较只需一次计算，编译器可以优化
//   - 自动生成所有比较操作符，只需定义一次
//
// 返回类型:
//   - std::strong_ordering - 强序，值完全有序 (整数类型)
//   - std::weak_ordering  - 弱序，值可以等价 (字符串，忽略大小写)
//   - std::partial_ordering - 偏序，可能无法比较 (浮点数，NaN)
//
// 语法:
//   - auto operator<=>(const T&) const = default;  // 自动生成
//   - auto operator<=>(const T& other) const { ... } // 自定义
//
// 使用方式:
//   - result < 0  表示 a < b
//   - result == 0 表示 a == b
//   - result > 0  表示 a > b
// ============================================================================

namespace chapter_spaceship {
    
    // 三路比较示例 - 使用默认生成
    struct Point {
        int x, y;
        
        // = default 告诉编译器自动生成三路比较
        // 编译器会按成员声明顺序比较所有成员
        // 对于 Point: 先比较 x，如果相等再比较 y
        auto operator<=>(const Point&) const = default;
        
        // C++20 自动生成 ==，所以可以省略
        // 如果自定义了 <=>，也可以自定义 ==
        bool operator==(const Point&) const = default;
    };
    
    // 自定义三路比较 - 按优先级比较
    struct Widget {
        int priority;
        std::string name;
        
        // 先按 priority 比较，如果 priority 相等再按 name 比较
        // 这是典型的"主键-次键"比较模式
        auto operator<=>(const Widget& other) const {
            // std::compare_three_way_result_t<T> 获取比较结果的类型
            // 或者直接使用 auto，让编译器推断
            if (auto cmp = priority <=> other.priority; cmp != 0) {
                // 如果 priority 不相等，直接返回结果
                return cmp;
            }
            // priority 相等，继续比较 name
            return name <=> other.name;
        }
    };
    
    void demo_spaceship() {
        std::cout << "\n=== 4.1 三路比较 ===" << std::endl;
        
        Point p1{1, 2};
        Point p2{1, 3};
        
        // 使用 <=> 进行三路比较
        // result 是 std::strong_ordering 类型
        auto result = p1 <=> p2;
        if (result < 0) {
            std::cout << "p1 < p2" << std::endl;
        } else if (result > 0) {
            std::cout << "p1 > p2" << std::endl;
        } else {
            std::cout << "p1 == p2" << std::endl;
        }
        
        // C++20 支持链式比较
        // 可以直接使用 <, <=, >, >= 操作符
        // 编译器会自动调用 <=>
        std::cout << "p1 == p2: " << (p1 == p2) << std::endl;
        std::cout << "p1 != p2: " << (p1 != p2) << std::endl;
        std::cout << "p1 < p2: " << (p1 < p2) << std::endl;
        
        Widget w1{1, "alpha"};
        Widget w2{2, "beta"};
        
        // 自定义比较
        std::cout << "w1 < w2: " << (w1 < w2) << std::endl;
    }
}

// ============================================================================
// 章节 5: constinit 和 constexpr - 编译期计算
// ============================================================================
// constinit (C++20 新增):
//   - 强制变量在编译期初始化
//   - 主要用于静态/线程局部变量
//   - 避免"静态初始化顺序灾难" (Static Initialization Order Fiasco)
//   - 如果变量无法在编译期初始化，constinit 会导致编译错误
//
// constexpr (C++11 引入，C++20/23 扩展):
//   - 可以在编译期求值的函数或变量
//   - C++20 扩展: 可以在 constexpr 函数中使用 dynamic_cast, try-catch 等
//   - C++20 扩展: constexpr 虚拟函数
//   - C++23 扩展: constexpr 函数可以分配动态内存
//
// constinit vs constexpr:
//   - constinit: 只保证编译期初始化，不保证值不可变
//   - constexpr: 编译期常量，值不可变
//   - 可以同时使用: constinit constexpr int x = 10;
// ============================================================================

namespace chapter_constinit {
    
    // constinit: 强制编译期初始化
    // 用途: 防止"静态初始化顺序灾难"
    // 场景: 两个静态变量互相引用，如果初始化顺序不对会出问题
    // constinit 确保在程序启动前就完成初始化
    constinit int global_init = 42;
    
    // constexpr: 编译期计算
    // 递归 constexpr 函数 - C++11 就支持
    // 特点: 函数可以在编译期或运行时调用
    // 如果所有参数都是编译期常量，函数会在编译期求值
    constexpr int factorial(int n) {
        if (n <= 1) return 1;
        return n * factorial(n - 1);
    }
    
    void demo_constinit() {
        std::cout << "\n=== 5.1 constinit ===" << std::endl;
        
        // constinit 变量可以在运行时读取
        std::cout << "constinit global_init: " << global_init << std::endl;
        // constexpr 函数可以在运行时调用
        std::cout << "constexpr factorial(5): " << factorial(5) << std::endl;
        
        // 静态断言验证编译期计算
        // static_assert 在编译期检查，如果条件为 false 则编译失败
        static_assert(factorial(5) == 120, "factorial(5) should be 120");
    }
}

// ============================================================================
// 章节 6: std::format - 类型安全的格式化
// ============================================================================
// 什么是 std::format?
//   - C++20 引入的格式化库，灵感来自 Python 的 f-string 和 .format()
//   - 提供类型安全的格式化，避免 printf 的类型匹配问题
//   - 编译时检查格式字符串，减少运行时错误
//
// 为什么需要 std::format?
//   - printf("%s", x) 不安全，类型匹配依赖程序员
//   - iostream 性能较差，代码冗长
//   - std::format 结合了两者优点: 类型安全 + 性能好
//
// 语法:
//   - std::format("格式字符串", 参数...)
//   - 格式: {索引:格式} 或 {索引:格式}
//
// 格式说明符:
//   - 位置参数: {0}, {1}, {2}...
//   - 对齐: {:<左对齐}, {:>右对齐}, {:^居中}
//   - 填充: {:*<10} 用 * 填充到 10 字符
//   - 数值: {:d} 十进制, {:x} 十六进制, {:o} 八进制, {:b} 二进制
//   - 浮点: {:.4f} 4 位小数, {:.2e} 科学计数法
//   - 宽度: {:10} 最小宽度 10
// ============================================================================

namespace chapter_format {
    
    void demo_format() {
        std::cout << "\n=== 6.1 std::format ===" << std::endl;
        
        // 基本格式化
        // {} 是占位符，按顺序被参数替换
        // 类似于 Python 的 "Hello {}!".format("World")
        std::string s = std::format("Hello {}!", "World");
        std::cout << s << std::endl;
        
        // 位置参数
        // {0} 表示第一个参数，{1} 表示第二个参数
        // 可以重复使用同一个参数
        std::cout << std::format("{0} {1} {0}", "Hello", "World") << std::endl;
        
        // 数值格式化
        // {:.4f} 表示浮点数，保留 4 位小数
        // {:x} 表示十六进制，{:#x} 带 0x 前缀
        std::cout << std::format("PI = {:.4f}", 3.14159265358979) << std::endl;
        std::cout << std::format("Hex: {:#x}", 255) << std::endl;
        
        // 对齐
        // > 右对齐，< 左对齐，^ 居中
        // 宽度放在对齐符号前面
        std::cout << std::format("|{:>10}|", "right") << std::endl;
        std::cout << std::format("|{:<10}|", "left") << std::endl;
        std::cout << std::format("|{:^10}|", "center") << std::endl;
        
        // 填充字符
        // 可以用任意字符填充，默认是空格
        // :*<10 表示用 * 填充，左对齐，总宽度 10
        std::cout << std::format("|{:*<10}|", "fill") << std::endl;
        
        // 复合格式
        // 0 表示用 0 填充，6 表示宽度 6，d 表示整数
        // 等价于 printf("%06d", 42)
        std::cout << std::format("Value: {:06d}", 42) << std::endl;
        
        // 更多格式示例:
        // std::format("{:b}", 255)    -> "11111111" 二进制
        // std::format("{:o}", 255)    -> "377"       八进制
        // std::format("{:.2e}", 1234) -> "1.23e+03"  科学计数
        // std::format("{:+d}", 42)    -> "+42"       显示正号
    }
}

// ============================================================================
// 章节 7: std::jthread 和 std::stop_token - 可取消的线程
// ============================================================================
//
// std::jthread (Joinable Thread):
//   - jthread = joinable thread，可 join 的线程
//   - 与 std::thread 的主要区别:
//     1. 析构时自动 join (不会 detached 或崩溃)
//     2. 内置 stop_token 支持协作式取消
//   - RAII 思想: 资源获取即初始化，析构即清理
//   - 目的: 减少线程管理错误 (忘记 join 导致僵尸线程)
//
// std::stop_token 和 std::stop_source:
//   - stop_token: 用于查询停止请求 (类似标志位)
//   - stop_source: 用于发出停止请求 (可以控制多个 stop_token)
//   - 协作式取消: 不是强制杀死线程，而是设置标志让线程自行退出
//   - 优点: 线程可以在安全点检查并优雅退出
//
// 工作原理:
//   1. 创建 std::jthread 时，自动创建 std::stop_token
//   2. 线程函数可以接收 std::stop_token 参数
//   3. 调用 stop_source.request_stop() 设置停止标志
//   4. 线程定期检查 st.stop_requested()，如果为 true 则退出
//   5. jthread 析构时，如果没有 join，会自动调用 join
//
// 为什么需要协作式取消?
//   - std::thread::detach() 后无法控制线程
//   - std::terminate() 强制终止，不安全
//   - 协作式取消让线程在安全点退出，清理资源
// ============================================================================

namespace chapter_jthread {
    
    // 工作函数，接收 stop_token 参数
    // 线程函数签名可以是: void f(std::stop_token)
    // jthread 会自动传递 stop_token
    //
    // st.stop_requested() 返回 bool
    // - true: 有人请求停止，线程应该退出
    // - false: 继续运行
    void worker(std::stop_token st, int id) {
        // 线程主循环
        // 每次循环检查停止请求
        while (!st.stop_requested()) {
            std::cout << "Worker " << id << " running..." << std::endl;
            std::this_thread::sleep_for(std::chrono::milliseconds(100));
        }
        // 收到停止请求，优雅退出
        std::cout << "Worker " << id << " stopped" << std::endl;
    }
    
    void demo_jthread() {
        std::cout << "\n=== 7.1 std::jthread ===" << std::endl;
        
        // 创建 jthread
        // 语法: std::jthread t(函数, 参数...)
        // jthread 会自动创建 stop_token 并传递给 worker
        std::jthread t1(worker, 1);
        std::jthread t2(worker, 2);
        
        // 主线程运行一段时间
        std::this_thread::sleep_for(std::chrono::milliseconds(350));
        
        // jthread 析构时自动 join
        // 如果 t1 或 t2 还在运行，会等待它们结束
        // 这是 jthread 最重要的特性: 防止线程泄漏
        
        // 手动停止 (可选)
        // t1.request_stop();  // 请求停止 t1
        // t1.join();         // 等待 t1 结束
        
        std::cout << "Main: threads will stop automatically" << std::endl;
        
        // jthread 的优势:
        // 1. 析构自动 join - 不会忘记等待线程结束
        // 2. 内置停止机制 - 不需要自己写标志位
        // 3. RAII - 异常情况下也能正确清理
    }
    
    // 高级示例: 使用 stop_source 手动控制停止
    void demo_stop_source() {
        std::cout << "\n=== 7.2 std::stop_source ===" << std::endl;
        
        // 创建 stop_source - 可以控制停止请求
        std::stop_source stop_src;
        
        // 获取 stop_token (可以从 stop_source 获取)
        std::stop_token st = stop_src.get_token();
        
        // 创建 jthread，传递 stop_token
        std::jthread t([](std::stop_token st) {
            while (!st.stop_requested()) {
                std::cout << "Working..." << std::endl;
                std::this_thread::sleep_for(std::chrono::milliseconds(50));
            }
            std::cout << "Stopped" << std::endl;
        }, st);
        
        std::this_thread::sleep_for(std::chrono::milliseconds(150));
        
        // 请求停止 - 所有共享此 stop_source 的线程都会收到
        stop_src.request_stop();
        
        // t 会在 request_stop() 后自然退出
    }
}

// ============================================================================
// 章节 8: consteval - 强制编译期求值
// ============================================================================
// consteval (C++20 新增):
//   - "立即函数" (Immediate Function)
//   - 强制函数必须在编译期求值，否则编译失败
//   - 与 constexpr 的区别:
//     - constexpr: 可以编译期或运行时求值，取决于参数
//     - consteval: 必须在编译期求值，运行时使用会编译失败
//
// 为什么需要 consteval?
//   - 某些场景需要编译期常量
//   - 防止意外使用运行时值
//   - 元编程场景: 模板参数、数组大小等必须编译期确定
//
// 使用场景:
//   - 编译期计算: 幻数、哈希值、配置等
//   - 类型操作: 获取类型信息
//   - 防止错误: 确保某些函数不会在运行时被调用
// ============================================================================

namespace chapter_consteval {
    
    // consteval 函数
    // 特点: 调用时必须提供编译期常量
    // 如果传入变量 (运行时值)，编译会失败
    consteval int square(int x) {
        return x * x;
    }
    
    // consteval 也可以用于变量
    consteval int get_value() {
        return 42;
    }
    
    // 与 constexpr 的区别:
    // - constexpr: 可以编译期或运行时求值
    // - consteval: 必须编译期求值
    
    void demo_consteval() {
        std::cout << "\n=== 8.1 consteval ===" << std::endl;
        
        // 编译期求值 - 正确用法
        // 字面量 5 是编译期常量，所以 square(5) 在编译期求值
        constexpr int result = square(5);
        static_assert(result == 25);  // 编译期断言
        
        // consteval 变量
        // consteval int val = get_value(); // 编译期常量
        
        // 运行时使用会编译失败:
        // int n = 5;
        // int r = square(n);  // Error: n 不是编译期常量
        // 编译器报错: "call to consteval function is not a constant expression"
        
        // consteval 的典型用途:
        // 1. 模板参数必须编译期确定
        //    template<int N> struct Array { int arr[N]; };
        //    Array<square(3)> a;  // square(3) 必须在编译期求值
        
        // 2. switch-case 标签必须编译期确定
        //    constexpr int v = square(2);
        //    switch(x) { case v: ... }
        
        // 3. 数组大小必须编译期确定
        //    int arr[square(3)];  // 9 个元素
        
        std::cout << "consteval result: " << result << std::endl;
    }
}

// ============================================================================
// 章节 9: [[likely]] 和 [[unlikely]] - 分支预测提示
// ============================================================================
// 什么是属性 (Attribute)?
//   - C++ 属性是给编译器的提示或指令
//   - 语法: [[属性名]] 或 [[属性名(参数)]]
//   - 用于优化、警告控制、兼容性等
//
// [[likely]] 和 [[unlikely]]:
//   - 告诉编译器哪个分支更可能执行
//   - 帮助 CPU 分支预测，提高流水线效率
//   - 属于"分支预测提示" (Branch Prediction Hints)
//
// 使用场景:
//   - [[likely]]: 正常路径/成功路径
//   - [[unlikely]]: 错误处理/边界条件
//
// 注意事项:
//   - 编译器可能忽略这些提示
//   - 过度使用可能适得其反
//   - 只在性能关键代码中使用
// ============================================================================

namespace chapter_likely {
    
    void demo_likely_unlikely() {
        std::cout << "\n=== 9.1 [[likely]]/[[unlikely]] ===" << std::endl;
        
        // 示例: 查找特定值
        // 假设我们期望找到的概率很低
        for (int i = 0; i < 10; ++i) {
            if (i == 5) [[unlikely]] {
                // 稀有事件，用 unlikely 标记
                std::cout << "Found at " << i << std::endl;
            } else {
                std::cout << i << " ";
            }
        }
        std::cout << std::endl;
        
        // 更多示例:
        // switch 语句中
        // int status = get_status();
        // switch (status) {
        //     case OK: [[likely]] handle_ok(); break;
        //     case ERROR: [[unlikely]] handle_error(); break;
        // }
        
        // 循环中
        // while (true) {
        //     auto item = queue.pop();
        //     if (!item) [[unlikely]] {
        //         break;  // 队列为空，稀有情况
        //     }
        //     process(item);  // 正常情况
        // }
    }
}

// ============================================================================
// 章节 10: 模块系统 (Module System) - C++20 新特性
// ============================================================================
// 什么是模块?
//   - 模块是 C++20 引入的新代码组织方式，替代传统的头文件
//   - 目的: 解决头文件的种种问题
//
// 传统头文件的问题:
//   1. 重复包含: #ifndef/#pragma once 需要
//   2. 编译时间: 每次包含头文件都要重新解析
//   3. 宏污染: 头文件中的宏可能影响其他代码
//   4. 顺序依赖: #include 顺序可能影响结果
//
// 模块的优势:
//   1. 只编译一次: 模块接口只编译一次
//   2. 隔离性: 模块内部的宏不会泄漏
//   3. 依赖清晰: import 明确表示依赖
//   4. 更快的编译: 模块是二进制格式，导入更快
//
// 模块的组成:
//   1. 模块接口 (.cppm 文件): 导出声明
//   2. 模块实现 (.cpp 文件): 不导出的实现
//   3. 模块分区: 大模块可以分割
//
// 关键字:
//   - module: 声明模块
//   - export: 导出内容给其他模块
//   - import: 导入其他模块
//   - import std; : 导入标准库模块 (C++23)
// ============================================================================

// 模块声明示例 (实际使用需要正确的文件扩展名和编译器支持)
// 
// 文件: my_module.cppm (模块接口文件)
// ----------------------------------------
// module;                      // 模块单元开始
//
// export module my_module;     // 导出模块名
//
// // 导出的内容 - 其他模块可以 import
// export int add(int a, int b) {
//     return a + b;
// }
//
// export {
//     int multiply(int a, int b);
//     void process();
// }
//
// // 内部内容 - 不导出，其他模块不可见
// namespace {
//     void internal_func() { }
// }
//
// 文件: my_module_impl.cpp (模块实现文件)
// ----------------------------------------
// module my_module;            // 属于 my_module 模块
//
// int multiply(int a, int b) {
//     return a * b;
// }
//
// void process() { }

// 使用模块
// ----------------------------------------
// import my_module;            // 导入模块
// 
// int main() {
//     int r = add(1, 2);       // 使用模块中的函数
// }

// C++23 标准库模块
// ----------------------------------------
// import std;                  // 导入整个标准库 (C++23)
// import std.io;              // 只导入 I/O 部分 (C++23)
// 
// std::cout << "Hello" << std::endl;  // 直接使用，无需 #include

// ============================================================================
// 更多 C++20 特性简述
// ============================================================================
// 
// 1. std::source_location - 获取代码位置信息
//    用于日志、调试、错误报告
//
// 2. std::bind_front - 绑定成员函数
//    类似 std::bind，但更简洁
//
// 3. std::erase / std::erase_if - 容器删除
//    更安全的 erase-remove idiom
//
// 4. std::views::common - 转为公共范围
//    统一不同容器的迭代器类型
//
// 5. std::atomic<std::shared_ptr> - 原子智能指针
//    线程安全的 shared_ptr
//
// 6. std::format 详细格式:
//    {:b}     - 二进制
//    {:d}     - 十进制
//    {:o}     - 八进制
//    {:x}     - 十六进制(小写)
//    {:X}     - 十六进制(大写)
//    {:f}     - 浮点数
//    {:.2f}   - 浮点数，2位小数
//    {:e}     - 科学计数法
//    {:E}     - 科学计数法(大写E)
//    {:p}     - 指针地址
//    {:c}     - 字符
//    {:s}     - 字符串
//    {}       - 默认格式
// ============================================================================

// ============================================================================
// 主函数
// ============================================================================

int main() {
    std::cout << "===============================================" << std::endl;
    std::cout << "       C++20 现代特性教程" << std::endl;
    std::cout << "===============================================" << std::endl;
    
    // 章节 1: Concepts
    chapter_concepts::demo_concepts();
    chapter_concepts::demo_concept_composition();
    chapter_concepts::demo_std_concepts();
    
    // 章节 2: Ranges
    chapter_ranges::demo_range_adaptors();
    chapter_ranges::demo_range_operations();
    chapter_ranges::demo_iota();
    chapter_ranges::demo_split_join();
    
    // 章节 3: Span
    chapter_span::demo_span();
    
    // 章节 4: 三路比较
    chapter_spaceship::demo_spaceship();
    
    // 章节 5: constinit
    chapter_constinit::demo_constinit();
    
    // 章节 6: format
    chapter_format::demo_format();
    
    // 章节 7: jthread
    chapter_jthread::demo_jthread();
    
    // 章节 8: consteval
    chapter_consteval::demo_consteval();
    
    // 章节 9: likely/unlikely
    chapter_likely::demo_likely_unlikely();
    
    std::cout << "\n===============================================" << std::endl;
    std::cout << "           C++20 特性演示完成!" << std::endl;
    std::cout << "===============================================" << std::endl;
    
    return 0;
}
