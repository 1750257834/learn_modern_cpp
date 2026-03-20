/**
 * =============================================================================
 * C++23 现代特性教程
 * =============================================================================
 * 
 * C++23 - 完善与增强
 * 核心主题: std::expected, std::mdspan, std::print, constexpr 扩展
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
#include <expected>
// 注意: std::print 需要 GCC 14+ 或 C++26 支持
// 下面使用 std::format 替代
#include <span>
#include <ranges>
#include <concepts>
#include <compare>
#include <format>
#include <chrono>
#include <thread>
#include <functional>
#include <iterator>
#include <type_traits>
#include <utility>
#include <map>
#include <set>
#include <list>
#include <deque>
#include <iomanip>
#include <cassert>
#include <source_location>
#include <cstddef>

// ============================================================================
// 章节 1: std::expected - 错误处理
// ============================================================================
// 宏观设计: 就像"有保障的快递"——要么送到正确物品，要么返回错误原因
// 底层原理: 类似 std::variant，但语义上区分"正常"和"错误"
// HPC 考量: 替代异常或错误码，更清晰的错误传播
// ============================================================================

namespace chapter_expected {
    
    // 错误类型
    enum class ErrorCode {
        invalid_input,
        computation_failed,
        out_of_memory,
        timeout
    };
    
    // 使用 expected 返回结果或错误
    std::expected<int, ErrorCode> divide(int a, int b) {
        if (b == 0) {
            return std::unexpected(ErrorCode::invalid_input);
        }
        return a / b;
    }
    
    // 链式操作
    std::expected<int, ErrorCode> safe_square(std::expected<int, ErrorCode> val) {
        if (!val) {
            return std::unexpected(val.error());
        }
        return (*val) * (*val);
    }
    
    void demo_expected() {
        std::cout << "\n=== 1.1 std::expected ===" << std::endl;
        
        // 成功情况
        auto result1 = divide(10, 2);
        if (result1) {
            std::cout << "10 / 2 = " << *result1 << std::endl;
        }
        
        // 失败情况
        auto result2 = divide(10, 0);
        if (!result2) {
            std::cout << "Error: division by zero" << std::endl;
        }
        
        // 使用 and_then 链式操作
        auto chained = divide(10, 2)
            .and_then(safe_square);
        if (chained) {
            std::cout << "(10/2)^2 = " << *chained << std::endl;
        }
        
        // 使用 or_else 处理错误
        auto result3 = divide(10, 0).or_else([](ErrorCode) {
            return std::expected<int, ErrorCode>(1);  // 默认值
        });
        std::cout << "With fallback: " << *result3 << std::endl;
        
        // map 变换
        auto mapped = divide(10, 2).transform([](int x) { 
            return x * 2; 
        });
        std::cout << "Mapped: " << *mapped << std::endl;
    }
}

// ============================================================================
// 章节 2: std::print - 简化输出
// ============================================================================
// 宏观设计: 就像"即插即用的打印机"——简单统一的打印接口
// 底层原理: 类似 std::format，但直接输出到流
// HPC 考量: 比 iostream 更高效，比 printf 更安全
// ============================================================================

namespace chapter_print {
    
    void demo_print() {
        std::cout << "\n=== 2.1 std::print ===" << std::endl;
        
        // 基本打印 (使用 std::format 替代 std::print)
        std::cout << std::format("Hello, World!\n");
        
        // 格式化打印
        std::cout << std::format("Value: {}, PI: {:.4f}\n", 42, 3.14159265358979);
        
        // std::println (C++26)
        std::cout << std::format("Line 1\n");
        std::cout << std::format("Line 2\n");
    }
}

// ============================================================================
// 章节 3: std::mdspan - 多维视图
// ============================================================================
// 宏观设计: 就像"多维切菜板"——统一视图管理不同布局的多维数据
// 底层原理: 描述符(指针+ strides + extents)，不拥有数据
// HPC 考量: GPU/CPU 数据共享，标准化的多维数组视图
// ============================================================================

namespace chapter_mdspan {
    
    void demo_mdspan() {
        std::cout << "\n=== 3.1 std::mdspan ===" << std::endl;
        
        // std::mdspan: C++23 标准化的多维数组视图
        // 不拥有数据，只提供视图
        std::vector<double> data(9, 1.0);
        
        // 创建 3x3 行主序 mdspan
        // 参数: 数据指针, 行数, 列数
        std::mdspan m(data.data(), 3, 3);
        
        // 访问元素: m(i, j) 而不是 m[i][j]
        m(0, 0) = 1.0;
        m(0, 1) = 2.0;
        m(0, 2) = 3.0;
        
        std::cout << "Matrix 3x3:" << std::endl;
        for (size_t i = 0; i < m.extent(0); ++i) {
            for (size_t j = 0; j < m.extent(1); ++j) {
                std::cout << m(i, j) << " ";
            }
            std::cout << std::endl;
        }
        
        // 子视图: 取第一行
        // 使用 stride 手动计算
        auto row0 = std::mdspan(m.data() + m.stride(0) * 0, 1, 3);
        std::cout << "Row 0: ";
        for (size_t j = 0; j < row0.extent(1); ++j) {
            std::cout << row0(0, j) << " ";
        }
        std::cout << std::endl;
        
        // 布局: std::layout_left (列主序), std::layout_right (行主序)
    }
}

// ============================================================================
// 章节 4: constexpr 扩展
// ============================================================================
// C++23 大幅扩展了 constexpr 支持
// ============================================================================

namespace chapter_constexpr_ext {
    
    // C++23: constexpr vector (有限支持)
    // 注意: 完全的 constexpr vector 需要编译器支持
    
    // constexpr string (有限支持)
    constexpr std::string_view get_name() {
        return "constexpr_string";
    }
    
    // constexpr new/delete
    constexpr int* allocate_int() {
        int* p = new int(42);
        return p;
    }
    
    constexpr void deallocate_int(int* p) {
        delete p;
    }
    
    constexpr int use_dynamic() {
        int* p = allocate_int();
        int val = *p;
        deallocate_int(p);
        return val;
    }
    
    void demo_constexpr_ext() {
        std::cout << "\n=== 4.1 constexpr 扩展 ===" << std::endl;
        
        // 编译期计算
        constexpr std::string_view name = get_name();
        static_assert(name.size() > 0);
        std::cout << "constexpr string_view: " << name << std::endl;
        
        constexpr int val = use_dynamic();
        static_assert(val == 42);
        std::cout << "constexpr dynamic: " << val << std::endl;
    }
}

// ============================================================================
// 章节 5: std::to_underlying
// ============================================================================
// 宏观设计: 就像"提取身份证号"——获取枚举的底层整数值
// 底层原理: 编译期操作，无运行时开销
// ============================================================================

namespace chapter_to_underlying {
    
    enum class Color : int {
        red = 1,
        green = 2,
        blue = 3
    };
    
    void demo_to_underlying() {
        std::cout << "\n=== 5.1 std::to_underlying ===" << std::endl;
        
        Color c = Color::green;
        
        // C++23 前需要强制转换
        // int val = static_cast<int>(c);
        
        // C++23: to_underlying
        int val = std::to_underlying(c);
        std::cout << "Color::green underlying: " << val << std::endl;
        
        static_assert(std::to_underlying(Color::blue) == 3);
    }
}

// ============================================================================
// 章节 6: std::views::chunk_by (C++23)
// ============================================================================

namespace chapter_chunk_by {
    
    void demo_chunk_by() {
        std::cout << "\n=== 6.1 std::views::chunk_by ===" << std::endl;
        
        std::vector<int> v = {1, 2, 3, 4, 5, 6, 7, 8, 9};
        
        // 按条件分组 (相邻元素满足条件则同组)
        auto is_same_parity = [](int a, int b) {
            return (a % 2) == (b % 2);
        };
        
        auto chunks = v | std::views::chunk_by(is_same_parity);
        
        std::cout << "Chunks (same parity): ";
        for (auto chunk : chunks) {
            std::cout << "[";
            for (int x : chunk) std::cout << x << " ";
            std::cout << "] ";
        }
        std::cout << std::endl;
    }
}

// ============================================================================
// 章节 7: std::ranges::to (C++23)
// ============================================================================
// 宏观设计: 就像"自动分类机"——直接把视图管道转为容器
// 底层原理: 运算符 | std::ranges::to<Container>()
// HPC 考量: 避免手动创建中间容器，代码更简洁
// ============================================================================

namespace chapter_ranges_to {
    
    void demo_ranges_to() {
        std::cout << "\n=== 7.1 std::ranges::to ===" << std::endl;
        
        std::vector<int> v = {1, 2, 3, 4, 5};
        
        // C++23 std::ranges::to: 管道操作直接转容器
        // 语法: range | std::ranges::to<容器类型>()
        auto v2 = v 
            | std::views::transform([](int x) { return x * 2; })
            | std::ranges::to<std::vector>();
        
        std::cout << "Transformed (ranges::to): ";
        for (int x : v2) std::cout << x << " ";
        std::cout << std::endl;
        
        // 也可以转 set
        auto s = v | std::ranges::to<std::set<int>>();
        std::cout << "To set: ";
        for (int x : s) std::cout << x << " ";
        std::cout << std::endl;
    }
}

// ============================================================================
// 章节 8: 推导 this 指针 (deducing this)
// ============================================================================
// 允许在成员函数中推导 this 的类型
// ============================================================================

namespace chapter_deducing_this {
    
    struct Widget {
        int value;
        
        // 推导 this 指针类型
        auto get_value() const -> int {
            return value;
        }
        
        // 修改性方法
        auto set_value(int v) -> Widget& {
            value = v;
            return *this;
        }
        
        // 链式调用示例
        auto process() & {
            std::cout << "Processing lvalue widget" << std::endl;
            return *this;
        }
        
        auto process() && {
            std::cout << "Processing rvalue widget" << std::endl;
            return *this;
        }
    };
    
    void demo_deducing_this() {
        std::cout << "\n=== 8.1 deducing this ===" << std::endl;
        
        Widget w{42};
        std::cout << "Value: " << w.get_value() << std::endl;
        
        // 链式调用
        w.set_value(100).set_value(200);
        std::cout << "After chain: " << w.get_value() << std::endl;
        
        // 右值版本
        Widget{300}.process();
    }
}

// ============================================================================
// 章节 9: explicit(bool)
// ============================================================================
// 条件性 explicit
// ============================================================================

namespace chapter_explicit_bool {
    
    template<typename T>
    struct Wrapper {
        T value;
        
        // 默认构造函数
        Wrapper() = default;
        Wrapper(T v) : value(v) {}
        
        // 条件性 explicit: C++23 特性，需要 GCC 14+
        // 这里演示基本概念
        template<typename U>
        explicit(sizeof(U) > sizeof(T))
        Wrapper(const Wrapper<U>& other) : value(other.value) {}
    };
    
    void demo_explicit_bool() {
        std::cout << "\n=== 9.1 explicit(bool) ===" << std::endl;
        
        Wrapper<int> w1(42);  // 使用构造函数初始化
        // Wrapper<double> w2 = w1;  // 可能需要显式转换
        
        std::cout << "explicit(bool) demo complete, value = " << w1.value << std::endl;
    }
}

// ============================================================================
// 章节 10: std::source_location
// ============================================================================

namespace chapter_source_location {
    
    void log_error(const char* msg, 
                   std::source_location loc = std::source_location::current()) {
        std::cout << std::format("Error at {}:{} in {}: {}\n", 
                   loc.file_name(), 
                   loc.line(), 
                   loc.function_name(),
                   msg);
    }
    
    void demo_source_location() {
        std::cout << "\n=== 10.1 std::source_location ===" << std::endl;
        
        log_error("Something went wrong");
    }
}

// ============================================================================
// 章节 11: std::views::zip_transform
// ============================================================================

namespace chapter_zip_transform {
    
    void demo_zip_transform() {
        std::cout << "\n=== 11.1 std::views::zip_transform ===" << std::endl;
        
        std::vector<int> a = {1, 2, 3, 4, 5};
        std::vector<int> b = {10, 20, 30, 40, 50};
        
        // zip_transform: 对两个范围的对应元素应用函数
        auto result = std::views::zip_transform([](int x, int y) { 
            return x + y; 
        }, a, b);
        
        std::cout << "a + b = ";
        for (int x : result) {
            std::cout << x << " ";
        }
        std::cout << std::endl;
    }
}

// ============================================================================
// 主函数
// ============================================================================

int main() {
    std::cout << "===============================================" << std::endl;
    std::cout << "       C++23 现代特性教程" << std::endl;
    std::cout << "===============================================" << std::endl;
    
    // 章节 1: expected
    chapter_expected::demo_expected();
    
    // 章节 2: print
    chapter_print::demo_print();
    
    // 章节 3: mdspan
    chapter_mdspan::demo_mdspan();
    
    // 章节 4: constexpr 扩展
    chapter_constexpr_ext::demo_constexpr_ext();
    
    // 章节 5: to_underlying
    chapter_to_underlying::demo_to_underlying();
    
    // 章节 6: chunk_by
    chapter_chunk_by::demo_chunk_by();
    
    // 章节 7: ranges::to
    chapter_ranges_to::demo_ranges_to();
    
    // 章节 8: deducing this
    chapter_deducing_this::demo_deducing_this();
    
    // 章节 9: explicit(bool)
    chapter_explicit_bool::demo_explicit_bool();
    
    // 章节 10: source_location
    chapter_source_location::demo_source_location();
    
    // 章节 11: zip_transform
    chapter_zip_transform::demo_zip_transform();
    
    std::cout << "\n===============================================" << std::endl;
    std::cout << "           C++23 特性演示完成!" << std::endl;
    std::cout << "===============================================" << std::endl;
    
    return 0;
}
