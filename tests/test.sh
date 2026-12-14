#!/usr/bin/env bash
set -e

SCRIPT_DIR="$(cd "$(dirname "${BASH_SOURCE[0]}")" && pwd)"
ROOT_DIR="$(dirname "$SCRIPT_DIR")"
BUILD_DIR="$ROOT_DIR/build/tests"

mkdir -p "$BUILD_DIR"

CFLAGS="-Wall -Wextra -I$ROOT_DIR/include -fsanitize=address -g"
CXXFLAGS="-Wall -Wextra -I$ROOT_DIR/include -fsanitize=address -g"

echo "START C TESTS"
for file in "$SCRIPT_DIR"/c/*.c; do
    name=$(basename "$file" .c)
    echo "-> $name.c"
    gcc $CFLAGS "$file" -o "$BUILD_DIR/c_$name"
    "$BUILD_DIR/c_$name"
done

echo "START C++ TESTS"
for file in "$SCRIPT_DIR"/cpp/*.cpp; do
    name=$(basename "$file" .cpp)
    echo "-> $name.cpp"
    g++ $CXXFLAGS "$file" -o "$BUILD_DIR/cpp_$name"
    "$BUILD_DIR/cpp_$name"
done

echo "TESTS END"
