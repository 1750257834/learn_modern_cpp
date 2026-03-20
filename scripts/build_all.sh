#!/bin/bash
#===============================================================================
# 编译所有 C++ 特性教程并运行
#===============================================================================

set -e

# 颜色定义
RED='\033[0;31m'
GREEN='\033[0;32m'
YELLOW='\033[1;33m'
BLUE='\033[0;34m'
NC='\033[0m'

SCRIPT_DIR="$(cd "$(dirname "${BASH_SOURCE[0]}")" && pwd)"
BUILD_DIR="$SCRIPT_DIR/build"
mkdir -p "$BUILD_DIR"

echo -e "${BLUE}========================================${NC}"
echo -e "${BLUE}  现代 C++ 特性教程 - 编译脚本${NC}"
echo -e "${BLUE}========================================${NC}"

# C++11/14/17 混合版本
echo -e "${YELLOW}编译 cpp11_features.cpp (使用 C++17)...${NC}"
g++ -std=c++17 -O2 -Wall -Wextra -Wno-unused-variable "$SCRIPT_DIR/../src/cpp11_features.cpp" -o "$BUILD_DIR/cpp11_features" 2>&1 | grep -v "warning:" || true
echo -e "${GREEN}✓ cpp11_features 完成${NC}"

# C++14
echo -e "${YELLOW}编译 cpp14_features.cpp...${NC}"
g++ -std=c++14 -O2 -Wall -Wextra -Wno-unused-variable "$SCRIPT_DIR/../src/cpp14_features.cpp" -o "$BUILD_DIR/cpp14_features" 2>&1 | grep -v "warning:" || true
echo -e "${GREEN}✓ cpp14_features 完成${NC}"

# C++17
echo -e "${YELLOW}编译 cpp17_features.cpp...${NC}"
g++ -std=c++17 -O2 -Wall -Wextra -Wno-unused-variable "$SCRIPT_DIR/../src/cpp17_features.cpp" -o "$BUILD_DIR/cpp17_features" 2>&1 | grep -v "warning:" || true
echo -e "${GREEN}✓ cpp17_features 完成${NC}"

# C++20
echo -e "${YELLOW}编译 cpp20_features.cpp...${NC}"
g++ -std=c++20 -O2 -Wall -Wextra -Wno-unused-variable -pthread "$SCRIPT_DIR/../src/cpp20_features.cpp" -o "$BUILD_DIR/cpp20_features" 2>&1 | grep -v "warning:" || true
echo -e "${GREEN}✓ cpp20_features 完成${NC}"

# C++23 (需要 GCC 14)
echo -e "${YELLOW}编译 cpp23_features.cpp...${NC}"
if command -v g++-14 &> /dev/null; then
    g++-14 -std=c++2b -O2 -Wall -Wextra -Wno-unused-variable -pthread "$SCRIPT_DIR/../src/cpp23_features.cpp" -o "$BUILD_DIR/cpp23_features" 2>&1 | grep -v "warning:" || true
    echo -e "${GREEN}✓ cpp23_features 完成 (GCC 14)${NC}"
else
    echo -e "${RED}✗ GCC 14 未找到，跳过 C++23${NC}"
fi

# 综合演示
echo -e "${YELLOW}编译 integrated_demo.cpp...${NC}"
if command -v g++-14 &> /dev/null; then
    g++-14 -std=c++2b -O2 -Wall -Wextra -Wno-unused-variable -pthread "$SCRIPT_DIR/../src/integrated_demo.cpp" -o "$BUILD_DIR/integrated_demo" 2>&1 | grep -v "warning:" || true
    echo -e "${GREEN}✓ integrated_demo 完成 (GCC 14)${NC}"
else
    g++ -std=c++20 -O2 -Wall -Wextra -Wno-unused-variable -pthread "$SCRIPT_DIR/../src/integrated_demo.cpp" -o "$BUILD_DIR/integrated_demo" 2>&1 | grep -v "warning:" || true
    echo -e "${GREEN}✓ integrated_demo 完成 (C++20)${NC}"
fi

echo ""
echo -e "${BLUE}========================================${NC}"
echo -e "${BLUE}  所有编译完成！运行演示...${NC}"
echo -e "${BLUE}========================================${NC}"
echo ""

if [ -f "$BUILD_DIR/integrated_demo" ]; then
    echo -e "${YELLOW}运行 integrated_demo...${NC}"
    "$BUILD_DIR/integrated_demo"
fi
