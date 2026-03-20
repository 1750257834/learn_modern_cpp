#!/bin/bash
#===============================================================================
# 编译 C++20 特性教程
#===============================================================================

set -e

CXX="g++"
CXXFLAGS="-std=c++20 -O2 -Wall -Wextra -Wpedantic -pthread"
SRC_DIR="$(cd "$(dirname "${BASH_SOURCE[0]}")" && pwd)/../src"
BUILD_DIR="$(cd "$(dirname "${BASH_SOURCE[0]}")" && pwd)/build"

mkdir -p "$BUILD_DIR"

echo "编译 C++20 特性..."
$CXX $CXXFLAGS "$SRC_DIR/cpp20_features.cpp" -o "$BUILD_DIR/cpp20_features"

echo "编译成功！"
echo "运行: $BUILD_DIR/cpp20_features"
