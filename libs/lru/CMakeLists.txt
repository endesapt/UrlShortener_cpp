# --- LRU Cache (header-only шаблон) ---
# Boost предоставляется через Conan (find_package в корневом CMakeLists.txt)

add_library(cppshort_lru INTERFACE)
target_include_directories(cppshort_lru INTERFACE
    ${CMAKE_CURRENT_SOURCE_DIR}
)
target_link_libraries(cppshort_lru INTERFACE Boost::headers)

# --- tests ---
add_executable(lru_test lru_cache_test.cpp)
target_link_libraries(lru_test cppshort_lru GTest::gtest_main)

add_test(NAME LruTest COMMAND lru_test)
