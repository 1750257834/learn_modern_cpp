#!/bin/bash
#===============================================================================
# 编译 C++17 特性教程
#===============================================================================

set -e

CXX="g++"
CXXFLAGS="-std=c++17 -O2 -Wall -Wextra -Wpedantic"
SRC_DIR="$(cd "$(dirname "${BASH_SOURCE[0]}")" && pwd)/../src"
BUILD_DIR="$(cd "$(dirname "${BASH_SOURCE[0]}")" && pwd)/build"

mkdir -p "$BUILD_DIR"

echo "编译 C++17 特性..."
$CXX $CXXFLAGS "$SRC_DIR/cpp17_features.cpp" -o "$BUILD_DIR/cpp17_features"

echo "编译成功！"
echo "运行: $BUILD_DIR/cpp17_features"
