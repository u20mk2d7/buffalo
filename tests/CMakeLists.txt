add_executable(buffalo_tests
    test_tick_math.cpp
)

target_link_libraries(buffalo_tests
    PRIVATE
        buffalo::buffalo
        GTest::gtest_main
)

include(GoogleTest)
gtest_discover_tests(buffalo_tests)


