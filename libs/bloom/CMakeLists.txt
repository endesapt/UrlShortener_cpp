add_library(cppshort_bloom STATIC
    bloom_filter.cpp
)

target_include_directories(cppshort_bloom PUBLIC ${CMAKE_CURRENT_SOURCE_DIR})

# --- tests ---
add_executable(bloom_test bloom_filter_test.cpp)
target_link_libraries(bloom_test cppshort_bloom GTest::gtest_main)

add_test(NAME BloomTest COMMAND bloom_test)
