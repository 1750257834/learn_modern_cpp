#!/bin/bash
#===============================================================================
# 现代 C++ 特性教程 - 编译运行脚本
#===============================================================================

set -e

# 颜色定义
RED='\033[0;31m'
GREEN='\033[0;32m'
YELLOW='\033[1;33m'
BLUE='\033[0;34m'
NC='\033[0m' # No Color

# 检测编译器
echo -e "${BLUE}检测 C++ 编译器...${NC}"

if command -v g++ &> /dev/null; then
    CXX="g++"
    VERSION=$($CXX --version | head -n1)
    echo -e "${GREEN}找到 GCC: $VERSION${NC}"
elif command -v clang++ &> /dev/null; then
    CXX="clang++"
    VERSION=$($CXX --version | head -n1)
    echo -e "${GREEN}找到 Clang: $VERSION${NC}"
else
    echo -e "${RED}错误: 未找到 C++ 编译器${NC}"
    exit 1
fi

# 检查 C++23 支持
$CXX -std=c++23 -x c++ -E -dM /dev/null 2>/dev/null | grep -q "__cplusplus" && \
    echo -e "${GREEN}C++23 支持: 已启用${NC}" || \
    echo -e "${YELLOW}警告: 编译器可能不完全支持 C++23${NC}"

# 编译选项
CXXFLAGS="-std=c++23 -O2 -Wall -Wextra -Wpedantic"
LDFLAGS="-pthread"

# 源文件目录
SRC_DIR="$(cd "$(dirname "${BASH_SOURCE[0]}")" && pwd)"
PROJECT_ROOT="$(dirname "$SRC_DIR")"
BUILD_DIR="$PROJECT_ROOT/build"

# 创建构建目录
mkdir -p "$BUILD_DIR"

echo -e "${BLUE}开始编译...${NC}"

# 编译各个版本的特性文件
compile_file() {
    local src=$1
    local name=$(basename "$src" .cpp)
    local out="$BUILD_DIR/$name"
    
    echo -e "编译 $name..."
    $CXX $CXXFLAGS "$src" -o "$out" $LDFLAGS
}

# 编译所有源文件
cd "$SRC_DIR"

echo -e "${YELLOW}编译 C++11 特性...${NC}"
compile_file "$SRC_DIR/cpp11_features.cpp"

echo -e "${YELLOW}编译 C++14 特性...${NC}"
compile_file "$SRC_DIR/cpp14_features.cpp"

echo -e "${YELLOW}编译 C++17 特性...${NC}"
compile_file "$SRC_DIR/cpp17_features.cpp"

echo -e "${YELLOW}编译 C++20 特性...${NC}"
compile_file "$SRC_DIR/cpp20_features.cpp"

echo -e "${YELLOW}编译 C++23 特性...${NC}"
compile_file "$SRC_DIR/cpp23_features.cpp"

echo -e "${YELLOW}编译综合演示...${NC}"
compile_file "$SRC_DIR/integrated_demo.cpp"

echo -e "${GREEN}编译完成!${NC}"

# 运行演示
echo -e "${BLUE}运行综合演示...${NC}"
echo ""
"$BUILD_DIR/integrated_demo"

echo -e "${GREEN}所有任务完成!${NC}"
