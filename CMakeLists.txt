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
find_package(zstd REQUIRED)
find_package(OpenSSL REQUIRED)

# Conan Boost components don't always propagate include dirs properly
include_directories(${Boost_INCLUDE_DIRS})

# Conan generates zstd::libzstd_static, but userver expects zstd::zstd
if(NOT TARGET zstd::zstd AND TARGET zstd::libzstd_static)
    add_library(zstd_wrapper INTERFACE IMPORTED GLOBAL)
    set_property(TARGET zstd_wrapper PROPERTY INTERFACE_LINK_LIBRARIES zstd::libzstd_static)
    add_library(zstd::zstd ALIAS zstd_wrapper)
endif()

# Unit-test libraries (no userver, pure C++17 + Boost)
add_subdirectory(libs/slug)
add_subdirectory(libs/bloom)
add_subdirectory(libs/lru)
add_subdirectory(libs/ratelimit)

# Services with userver
add_subdirectory(services/auth-service)
add_subdirectory(services/link-service)
add_subdirectory(services/redirect-service)
