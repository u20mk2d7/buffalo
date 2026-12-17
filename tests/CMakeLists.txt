find_package(GTest REQUIRED)
include(GoogleTest)

function(add_gtest_file target_name source_file)
  add_executable(${target_name} ${source_file})
  target_link_libraries(
    ${target_name}
      PRIVATE
        buffalo::buffalo
        GTest::gtest_main
        gtest::gtest
        jemalloc::jemalloc
        flatbuffers::flatbuffers
        mlpack::mlpack
        Armadillo::Armadillo
        cereal::cereal
        benchmark::benchmark_main
  )
  gtest_discover_tests(${target_name})
endfunction()

add_gtest_file(test_tick_math test_tick_math.cpp)
