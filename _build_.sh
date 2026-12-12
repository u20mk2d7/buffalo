#!/usr/bin/env bash
set -euo pipefail

PROFILE="${1:?usage: $0 gnu|clang|intel-sycl [build|test|bench]}"
MODE="${2:-test}"
OUT="build-${PROFILE}"
BUILD_DIR="${OUT}/build/Release"

echo "=== Cleaning ${OUT} ==="
rm -rf "${OUT}"

echo "=== Formatting source ==="
find src tests include -type f \( -name "*.cpp" -o -name "*.h" -o -name "*.hpp" \
    -o -name "*.c" -o -name "*.cc" -o -name "*.cxx" \) \
    -exec clang-format -i --style=file {} +

echo "=== Conan install (${PROFILE}) ==="
conan install . -pr:h="${PROFILE}" -pr:b="${PROFILE}" -s build_type=Release \
    -of="${OUT}" --build=missing

echo "=== Configure ==="
cmake -S . -B "${BUILD_DIR}" -G Ninja \
    -DCMAKE_TOOLCHAIN_FILE="${BUILD_DIR}/generators/conan_toolchain.cmake" \
    -DCMAKE_BUILD_TYPE=Release

echo "=== Build ==="
cmake --build "${BUILD_DIR}" --parallel

cmake --build "${BUILD_DIR}" --target buffalo_benchmarks --parallel

echo "=== Mode ==="
case "${MODE}" in
  build) ;;
  test)
    {
      ctest --test-dir "${BUILD_DIR}" --output-on-failure --parallel
      ${BUILD_DIR}/tests/runUnitTests
      ${BUILD_DIR}/tests/runUnitTests --gtest_filter='Suite.*'
      ${BUILD_DIR}/tests/runUnitTests --gtest_list_tests
      ${BUILD_DIR}/tests/runUnitTests --gtest_repeat=100 --gtest_shuffle   # catch flaky or order-dependent tests 
      ${BUILD_DIR}/tests/buffalo_test
    };;

  bench)
  {
      ${BUILD_DIR}/test/buffalo_benchmarks
  }

esac

ln -sf ${BUILD_DIR}/compile_commands.json compile_commands.json
