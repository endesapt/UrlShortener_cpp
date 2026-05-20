# --- LRU Cache (header-only шаблон, но тесты нуждаются в Boost.Intrusive) ---

# Boost.Intrusive зависит от других boost-заголовков (config, core, assert...).
# Проще скачать весь Boost headers, чем вычищать зависимости.
find_package(Boost 1.70 QUIET)
if(NOT Boost_FOUND)
    message(STATUS "Boost not found system-wide, will fetch Boost headers")
    include(FetchContent)
    FetchContent_Declare(
        boost_headers
        URL https://github.com/boostorg/boost/releases/download/boost-1.84.0/boost-1.84.0-headers-only.tar.gz
        DOWNLOAD_EXTRACT_TIMESTAMP TRUE
    )
    # Альтернатива: скачать полный архив
    FetchContent_Declare(
        boost_full
        URL https://archives.boost.io/release/1.84.0/source/boost_1_84_0.tar.gz
        DOWNLOAD_EXTRACT_TIMESTAMP TRUE
    )
    FetchContent_MakeAvailable(boost_full)
    set(BOOST_INCLUDE_DIR ${boost_full_SOURCE_DIR})
else()
    set(BOOST_INCLUDE_DIR ${Boost_INCLUDE_DIRS})
endif()

# Шаблонный header-only — не нужен отдельный target
# Но создадим interface library для единообразия
add_library(cppshort_lru INTERFACE)
target_include_directories(cppshort_lru INTERFACE
    ${CMAKE_CURRENT_SOURCE_DIR}
    ${BOOST_INCLUDE_DIR}
)

# --- tests ---
add_executable(lru_test lru_cache_test.cpp)
target_link_libraries(lru_test cppshort_lru GTest::gtest_main)

add_test(NAME LruTest COMMAND lru_test)
