#!/usr/bin/env bash
set -euo pipefail

echo "=== Cleaning build directory ==="
rm -rf build
(venv) localhost@mac buffalo % ln -sf build/release/compile_commands.json compile_commands.json

echo "=== Formatting source ==="
find ./ -type f \( \
    -name "*.cpp" -o \
    -name "*.h"   -o \
    -name "*.c"   -o \
    -name "*.hpp" -o \
    -name "*.cxx" -o \
    -name "*.cc" \
\) -exec clang-format -i --style=file {} +

# =========================================================

echo "=== Installing Conan dependencies library ==="
conan create . --build=missing --profile=default
conan install . --build=missing --profile=default

echo "=== Configuring & Compiling ==="
cmake --preset conan-release
cmake --build --preset conan-release --parallel
cmake --build --preset conan-release --target buffalo_benchmarks --parallel


echo "=== Compiling ==="
ctest --preset conan-release --output-on-failure
ctest --test-dir build/Release --output-on-failure

echo "=== Running Tests & Benchmarks ==="
./build/Release/tests/buffalo_benchmarks

echo "=== Executing Unit Test Binary ==="
./build/Release/tests/buffalo_tests
