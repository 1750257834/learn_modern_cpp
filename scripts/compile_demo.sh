#!/bin/bash
#===============================================================================
# 编译综合演示程序
#===============================================================================

set -e

CXX="g++-14"
CXXFLAGS="-std=c++2b -O2 -Wall -Wextra -Wpedantic -pthread"
SRC_DIR="$(cd "$(dirname "${BASH_SOURCE[0]}")" && pwd)/../src"
BUILD_DIR="$(cd "$(dirname "${BASH_SOURCE[0]}")" && pwd)/build"

mkdir -p "$BUILD_DIR"

echo "编译综合演示..."
$CXX $CXXFLAGS "$SRC_DIR/integrated_demo.cpp" -o "$BUILD_DIR/integrated_demo"

echo "编译成功，运行程序..."
"$BUILD_DIR/integrated_demo"
