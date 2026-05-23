cmake_minimum_required(VERSION 3.16)

add_library(cppshort_snowflake
    snowflake.cpp
)

target_include_directories(cppshort_snowflake PUBLIC
    ${CMAKE_CURRENT_SOURCE_DIR}
)

# Unit tests
add_executable(snowflake_test
    snowflake_test.cpp
)

target_link_libraries(snowflake_test PRIVATE
    cppshort_snowflake
    GTest::gtest_main
)

add_test(NAME SnowflakeTest COMMAND snowflake_test)
