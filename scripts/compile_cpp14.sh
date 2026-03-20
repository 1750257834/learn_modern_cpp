#!/bin/bash
#===============================================================================
# 编译 C++14 特性教程
#===============================================================================

set -e

CXX="g++"
CXXFLAGS="-std=c++14 -O2 -Wall -Wextra -Wpedantic"
SRC_DIR="$(cd "$(dirname "${BASH_SOURCE[0]}")" && pwd)/../src"
BUILD_DIR="$(cd "$(dirname "${BASH_SOURCE[0]}")" && pwd)/build"

mkdir -p "$BUILD_DIR"

echo "编译 C++14 特性..."
$CXX $CXXFLAGS "$SRC_DIR/cpp14_features.cpp" -o "$BUILD_DIR/cpp14_features"

echo "编译成功！"
echo "运行: $BUILD_DIR/cpp14_features"
