cmake_minimum_required(VERSION 3.16)

include(FetchContent)
FetchContent_Declare(
    userver
    GIT_REPOSITORY https://github.com/userver-framework/userver.git
    GIT_TAG v2.7
    GIT_SHALLOW TRUE
    DOWNLOAD_EXTRACT_TIMESTAMP TRUE
)

set(USERVER_BUILD_TESTS OFF CACHE BOOL "" FORCE)
set(USERVER_BUILD_SAMPLES OFF CACHE BOOL "" FORCE)
set(USERVER_FEATURE_POSTGRESQL ON CACHE BOOL "" FORCE)
set(USERVER_FEATURE_REDIS ON CACHE BOOL "" FORCE)
set(USERVER_FEATURE_GRPC OFF CACHE BOOL "" FORCE)
set(USERVER_FEATURE_KAFKA OFF CACHE BOOL "" FORCE)
set(USERVER_FEATURE_CLICKHOUSE OFF CACHE BOOL "" FORCE)
set(USERVER_FEATURE_MONGODB OFF CACHE BOOL "" FORCE)
set(USERVER_FEATURE_RABBITMQ OFF CACHE BOOL "" FORCE)
set(USERVER_FEATURE_ROCKS OFF CACHE BOOL "" FORCE)
set(USERVER_FEATURE_YDB OFF CACHE BOOL "" FORCE)
set(USERVER_FEATURE_TESTSUITE OFF CACHE BOOL "" FORCE)

if(NOT TARGET zstd::zstd AND TARGET zstd::libzstd_static)
    add_library(zstd_wrapper INTERFACE IMPORTED GLOBAL)
    set_property(TARGET zstd_wrapper PROPERTY INTERFACE_LINK_LIBRARIES zstd::libzstd_static)
    add_library(zstd::zstd ALIAS zstd_wrapper)
endif()

FetchContent_MakeAvailable(userver)

add_executable(redirect-service
    src/main.cpp
    src/components/bloom_filter_component.cpp
    src/components/lru_cache_component.cpp
    src/components/rate_limiter_component.cpp
    src/handlers/redirect.cpp
    src/resolver/resolver.cpp
)

target_include_directories(redirect-service PRIVATE
    ${CMAKE_CURRENT_SOURCE_DIR}/src
)

target_link_libraries(redirect-service PRIVATE
    userver::core
    userver-postgresql
    userver-redis
    cppshort_bloom
    cppshort_ratelimit
    zstd::zstd
)

add_custom_command(TARGET redirect-service POST_BUILD
    COMMAND ${CMAKE_COMMAND} -E copy_directory
    ${CMAKE_CURRENT_SOURCE_DIR}/configs $<TARGET_FILE_DIR:redirect-service>/configs
)
