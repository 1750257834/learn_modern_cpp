#!/bin/bash
#===============================================================================
# 编译 C++23 特性教程
#===============================================================================

set -e

CXX="g++-14"
CXXFLAGS="-std=c++2b -O2 -Wall -Wextra -Wpedantic -pthread"
SRC_DIR="$(cd "$(dirname "${BASH_SOURCE[0]}")" && pwd)/../src"
BUILD_DIR="$(cd "$(dirname "${BASH_SOURCE[0]}")" && pwd)/build"

mkdir -p "$BUILD_DIR"

echo "编译 C++23 特性..."
$CXX $CXXFLAGS "$SRC_DIR/cpp23_features.cpp" -o "$BUILD_DIR/cpp23_features"

echo "编译成功！"
echo "运行: $BUILD_DIR/cpp23_features"
