cmake_minimum_required(VERSION 3.16)
project(CppShort VERSION 0.1.0 LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)
set(CMAKE_EXPORT_COMPILE_COMMANDS ON)

enable_testing()

# Fetch GoogleTest for unit tests in libs/
include(FetchContent)
FetchContent_Declare(
    googletest
    URL https://github.com/google/googletest/archive/refs/tags/v1.14.0.zip
    DOWNLOAD_EXTRACT_TIMESTAMP TRUE
)
set(gtest_force_shared_crt ON CACHE BOOL "" FORCE)
FetchContent_MakeAvailable(googletest)

# Unit-test libraries (no userver, pure C++17 + Boost)
add_subdirectory(libs/slug)
add_subdirectory(libs/bloom)
add_subdirectory(libs/lru)
add_subdirectory(libs/ratelimit)

# Services with userver will be added later (Stage 1+)
# add_subdirectory(services/link-service)
# add_subdirectory(services/redirect-service)
