# libs/slug/CMakeLists.txt

add_library(cppshort_slug STATIC
    slug.cpp
)

target_include_directories(cppshort_slug PUBLIC ${CMAKE_CURRENT_SOURCE_DIR})

# --- tests ---
add_executable(slug_test slug_test.cpp)
target_link_libraries(slug_test cppshort_slug GTest::gtest_main)

add_test(NAME SlugTest COMMAND slug_test)
