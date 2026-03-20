/**
 * =============================================================================
 * 现代 C++ 特性综合演示
 * 从 C++11 到 C++23 展示完整演进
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
#include <expected>
#include <ranges>
#include <span>
#include <concepts>
#include <compare>
#include <format>
#include <chrono>
#include <thread>
#include <stop_token>
#include <functional>
#include <algorithm>
#include <numeric>
#include <type_traits>
#include <utility>
#include <map>
#include <set>
#include <iomanip>
// std::print 需要 C++26 或最新 GCC
// #include <print>  // 已在 C++26 中标准化
#include <cassert>

// ============================================================================
// 第一部分: C++11-14 基础回顾
// ============================================================================

namespace cpp11_14_basics {
    
    // C++11/14: constexpr 函数需要定义在全局或 namespace 作用域
    constexpr int factorial(int n) {
        if (n <= 1) return 1;
        return n * factorial(n - 1);
    }
    
    // C++11: auto / decltype
    void demo_auto_decltype() {
        std::cout << "\n========== C++11: auto / decltype ==========" << std::endl;
        
        auto a = 42;                    // 类型推导
        decltype(a) b = a;             // 类型查询
        
        // C++14: decltype(auto)
        decltype(auto) c = a;          // 保持引用属性
        
        std::cout << "a = " << a << ", b = " << b << ", c = " << c << std::endl;
    }
    
    // C++11: Lambda
    void demo_lambda() {
        std::cout << "\n========== C++11: Lambda ==========" << std::endl;
        
        auto add = [](int x, int y) { return x + y; };
        std::cout << "add(3, 4) = " << add(3, 4) << std::endl;
        
        // C++14: 泛型 Lambda
        auto generic_add = [](auto x, auto y) { return x + y; };
        std::cout << "generic_add(3, 4) = " << generic_add(3, 4) << std::endl;
        std::cout << "generic_add(3.14, 2.86) = " << generic_add(3.14, 2.86) << std::endl;
    }
    
    // C++11: 智能指针
    void demo_smart_ptr() {
        std::cout << "\n========== C++11: Smart Pointers ==========" << std::endl;
        
        auto uptr = std::make_unique<int>(42);
        std::cout << "unique_ptr value: " << *uptr << std::endl;
        
        auto sptr = std::make_shared<int>(100);
        std::cout << "shared_ptr value: " << *sptr << std::endl;
        std::cout << "shared_ptr use_count: " << sptr.use_count() << std::endl;
    }
    
    // C++11: constexpr
    void demo_constexpr() {
        std::cout << "\n========== C++11: constexpr ==========" << std::endl;
        
        constexpr int result = factorial(5);
        static_assert(result == 120);
        std::cout << "constexpr factorial(5) = " << result << std::endl;
    }
    
    // C++14: 变量模板
    template<typename T>
    constexpr T PI = T(3.141592653589793);
    
    void demo_variable_template() {
        std::cout << "\n========== C++14: Variable Templates ==========" << std::endl;
        
        std::cout << "PI<int> = " << PI<int> << std::endl;
        std::cout << "PI<double> = " << PI<double> << std::endl;
    }
}

// ============================================================================
// 第二部分: C++17 现代特性
// ============================================================================

namespace cpp17_features {
    
    // if constexpr
    template<typename T>
    auto get_value(const T& t) {
        if constexpr (std::is_pointer_v<T>) {
            return *t;
        } else {
            return t;
        }
    }
    
    void demo_if_constexpr() {
        std::cout << "\n========== C++17: if constexpr ==========" << std::endl;
        
        int x = 10;
        int* px = &x;
        
        std::cout << "get_value(x) = " << get_value(x) << std::endl;
        std::cout << "get_value(px) = " << get_value(px) << std::endl;
    }
    
    // 结构化绑定
    void demo_structured_binding() {
        std::cout << "\n========== C++17: Structured Binding ==========" << std::endl;
        
        auto [a, b, c] = std::make_tuple(1, 2.5, "hello");
        std::cout << "tuple: " << a << ", " << b << ", " << c << std::endl;
        
        std::map<std::string, int> m = {{"one", 1}, {"two", 2}};
        for (const auto& [key, value] : m) {
            std::cout << key << ": " << value << std::endl;
        }
    }
    
    // std::optional
    void demo_optional() {
        std::cout << "\n========== C++17: std::optional ==========" << std::endl;
        
        std::optional<int> opt1 = 42;
        std::optional<int> opt2 = std::nullopt;
        
        std::cout << "opt1: " << (opt1 ? std::to_string(*opt1) : "null") << std::endl;
        std::cout << "opt2.value_or(-1): " << opt2.value_or(-1) << std::endl;
    }
    
    // std::variant
    void demo_variant() {
        std::cout << "\n========== C++17: std::variant ==========" << std::endl;
        
        std::variant<int, double, std::string> v = 42;
        std::cout << "variant int: " << std::get<int>(v) << std::endl;
        
        v = 3.14;
        std::visit([](auto&& arg) { 
            std::cout << "variant visit: " << arg << std::endl; 
        }, v);
    }
    
    // std::string_view
    void demo_string_view() {
        std::cout << "\n========== C++17: std::string_view ==========" << std::endl;
        
        std::string str = "Hello, World!";
        std::string_view sv(str.c_str(), 5);
        
        std::cout << "string_view: " << sv << ", length: " << sv.length() << std::endl;
    }
    
    // std::span
    void demo_span() {
        std::cout << "\n========== C++17: std::span ==========" << std::endl;
        
        std::vector<int> v = {1, 2, 3, 4, 5};
        std::span<int> sp(v);
        
        std::cout << "span size: " << sp.size() << ", elements: ";
        for (int x : sp) std::cout << x << " ";
        std::cout << std::endl;
    }
    
    // 折叠表达式
    template<typename... Args>
    auto sum(Args... args) {
        return (... + args);
    }
    
    void demo_fold() {
        std::cout << "\n========== C++17: Fold Expressions ==========" << std::endl;
        std::cout << "sum(1,2,3,4,5) = " << sum(1, 2, 3, 4, 5) << std::endl;
    }
}

// ============================================================================
// 第三部分: C++20 范式升级
// ============================================================================

namespace cpp20_features {
    
    // Concepts
    template<typename T>
    concept Numeric = std::integral<T> || std::floating_point<T>;
    
    template<Numeric T>
    T add(T a, T b) { return a + b; }
    
    void demo_concepts() {
        std::cout << "\n========== C++20: Concepts ==========" << std::endl;
        std::cout << "add(3, 4) = " << add(3, 4) << std::endl;
    }
    
    // Ranges
    void demo_ranges() {
        std::cout << "\n========== C++20: Ranges ==========" << std::endl;
        
        std::vector<int> v = {1, 2, 3, 4, 5, 6, 7, 8, 9, 10};
        
        // 管道操作
        auto result = v 
            | std::views::filter([](int x) { return x % 2 == 0; })
            | std::views::transform([](int x) { return x * x; });
        
        std::cout << "Even numbers squared: ";
        for (int x : result) std::cout << x << " ";
        std::cout << std::endl;
    }
    
    // 三路比较
    struct Point {
        int x, y;
        auto operator<=>(const Point&) const = default;
    };
    
    void demo_spaceship() {
        std::cout << "\n========== C++20: Spaceship Operator ==========" << std::endl;
        
        Point p1{1, 2};
        Point p2{1, 3};
        
        auto cmp = p1 <=> p2;
        std::cout << "p1 <=> p2: " << (cmp < 0 ? "less" : cmp > 0 ? "greater" : "equal") << std::endl;
    }
    
    // std::format
    void demo_format() {
        std::cout << "\n========== C++20: std::format ==========" << std::endl;
        
        std::cout << std::format("Hello {}! PI = {:.4f}\n", "World", 3.14159265358979);
    }
    
    // consteval
    consteval int square(int x) { return x * x; }
    
    void demo_consteval() {
        std::cout << "\n========== C++20: consteval ==========" << std::endl;
        
        constexpr int result = square(5);
        static_assert(result == 25);
        std::cout << "consteval square(5) = " << result << std::endl;
    }
    
    // std::jthread
    void demo_jthread() {
        std::cout << "\n========== C++20: std::jthread ==========" << std::endl;
        
        std::jthread t([](std::stop_token st) {
            int count = 0;
            while (!st.stop_requested() && count < 3) {
                std::cout << "Worker running..." << std::endl;
                std::this_thread::sleep_for(std::chrono::milliseconds(50));
                count++;
            }
        });
        
        std::this_thread::sleep_for(std::chrono::milliseconds(100));
        std::cout << "jthread will auto-join" << std::endl;
    }
}

// ============================================================================
// 第四部分: C++23 完善增强
// ============================================================================

namespace cpp23_features {
    
    // std::expected
    std::expected<int, std::string> divide(int a, int b) {
        if (b == 0) return std::unexpected("Division by zero");
        return a / b;
    }
    
    void demo_expected() {
        std::cout << "\n========== C++23: std::expected ==========" << std::endl;
        
        auto r1 = divide(10, 2);
        if (r1) std::cout << "10 / 2 = " << *r1 << std::endl;
        
        auto r2 = divide(10, 0);
        if (!r2) std::cout << "Error: " << r2.error() << std::endl;
    }
    
    // std::print (使用 std::format 替代)
    void demo_print() {
        std::cout << "\n========== C++23: std::print ==========" << std::endl;
        
        std::cout << std::format("std::print: Value = {}, PI = {:.4f}\n", 42, 3.14159265);
    }
    
    // std::mdspan (GCC 13 不完全支持，注释掉)
    void demo_mdspan() {
        std::cout << "\n========== C++23: std::mdspan ==========" << std::endl;
        
        // std::mdspan 需要 GCC 14+ 或手动实现
        // 这里用手动 2D 数组模拟
        std::vector<double> data(9, 1.0);
        
        // 模拟 mdspan: 行主序 3x3
        auto idx = [&](size_t i, size_t j) -> double& { return data[i * 3 + j]; };
        
        idx(0,0) = 1.0; idx(0,1) = 2.0; idx(0,2) = 3.0;
        
        std::cout << "2D Matrix (simulated mdspan):" << std::endl;
        for (size_t i = 0; i < 3; ++i) {
            for (size_t j = 0; j < 3; ++j) {
                std::cout << idx(i, j) << " ";
            }
            std::cout << std::endl;
        }
    }
    
    // std::to_underlying
    enum class Color { red = 1, green = 2, blue = 3 };
    
    void demo_to_underlying() {
        std::cout << "\n========== C++23: std::to_underlying ==========" << std::endl;
        
        Color c = Color::green;
        int val = std::to_underlying(c);
        std::cout << "Color::green underlying value: " << val << std::endl;
    }
    
    // views::chunk_by
    void demo_chunk_by() {
        std::cout << "\n========== C++23: std::views::chunk_by ==========" << std::endl;
        
        std::vector<int> v = {1, 2, 3, 4, 5, 6};
        auto chunks = v | std::views::chunk_by(std::equal_to<int>{});
        
        std::cout << "Chunks: ";
        for (auto chunk : chunks) {
            std::cout << "[";
            for (int x : chunk) std::cout << x << " ";
            std::cout << "] ";
        }
        std::cout << std::endl;
    }
    
    // deducing this
    struct Widget {
        int value;
        
        auto process() & { 
            std::cout << "process()& for value: " << value << std::endl;
            return *this; 
        }
        
        auto process() && { 
            std::cout << "process()&& for value: " << value << std::endl;
            return *this; 
        }
    };
    
    void demo_deducing_this() {
        std::cout << "\n========== C++23: Deducing This ==========" << std::endl;
        
        Widget w{42};
        w.process();           // 调用 &
        Widget{100}.process(); // 调用 &&
    }
}

// ============================================================================
// 主函数 - 运行所有演示
// ============================================================================

int main() {
    std::cout << "================================================================" << std::endl;
    std::cout << "        现代 C++ 特性综合演示 (C++11 -> C++23)" << std::endl;
    std::cout << "================================================================" << std::endl;
    
    // C++11-14 基础
    cpp11_14_basics::demo_auto_decltype();
    cpp11_14_basics::demo_lambda();
    cpp11_14_basics::demo_smart_ptr();
    cpp11_14_basics::demo_constexpr();
    cpp11_14_basics::demo_variable_template();
    
    // C++17
    cpp17_features::demo_if_constexpr();
    cpp17_features::demo_structured_binding();
    cpp17_features::demo_optional();
    cpp17_features::demo_variant();
    cpp17_features::demo_string_view();
    cpp17_features::demo_span();
    cpp17_features::demo_fold();
    
    // C++20
    cpp20_features::demo_concepts();
    cpp20_features::demo_ranges();
    cpp20_features::demo_spaceship();
    cpp20_features::demo_format();
    cpp20_features::demo_consteval();
    cpp20_features::demo_jthread();
    
    // C++23
    cpp23_features::demo_expected();
    cpp23_features::demo_print();
    cpp23_features::demo_mdspan();
    cpp23_features::demo_to_underlying();
    cpp23_features::demo_chunk_by();
    cpp23_features::demo_deducing_this();
    
    std::cout << "\n================================================================" << std::endl;
    std::cout << "                    综合演示完成!" << std::endl;
    std::cout << "================================================================" << std::endl;
    
    return 0;
}
