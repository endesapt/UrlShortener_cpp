add_library(cppshort_ratelimit STATIC
    token_bucket.cpp
)

target_include_directories(cppshort_ratelimit PUBLIC ${CMAKE_CURRENT_SOURCE_DIR})

# --- tests ---
add_executable(ratelimit_test token_bucket_test.cpp)
target_link_libraries(ratelimit_test cppshort_ratelimit GTest::gtest_main)

add_test(NAME RatelimitTest COMMAND ratelimit_test)
