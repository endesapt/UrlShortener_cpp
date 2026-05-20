cmake_minimum_required(VERSION 3.16)
project(CppShort VERSION 0.1.0 LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)
set(CMAKE_EXPORT_COMPILE_COMMANDS ON)

# Помогаем CMake найти наши wrapper'ы для Conan-зависимостей
list(INSERT CMAKE_MODULE_PATH 0 ${CMAKE_SOURCE_DIR}/cmake/modules)

enable_testing()

# Dependencies managed by Conan
find_package(GTest REQUIRED)
find_package(Boost REQUIRED)

# Unit-test libraries (no userver, pure C++17 + Boost)
add_subdirectory(libs/slug)
add_subdirectory(libs/bloom)
add_subdirectory(libs/lru)
add_subdirectory(libs/ratelimit)

# Services with userver
add_subdirectory(services/link-service)
# add_subdirectory(services/redirect-service)
