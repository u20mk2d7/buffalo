add_executable(buffalo_tests
    test_tick_math.hpp
)

target_link_libraries(buffalo_tests
    PRIVATE
        buffalo::buffalo
        GTest::gtest_main
)

include(GoogleTest)
gtest_discover_tests(buffalo_tests)

add_executable(buffalo_benchmarks
    bench_tick_math.hpp
)

target_link_libraries(buffalo_benchmarks
    PRIVATE
        buffalo::buffalo
        benchmark::benchmark_main
)