cmake_minimum_required(VERSION 3.16)

add_executable(redirect-service
    src/main.cpp
    src/components/bloom_filter_component.cpp
    src/components/lru_cache_component.cpp
    src/components/rate_limiter_component.cpp
    src/components/slug_events_subscriber.cpp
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
