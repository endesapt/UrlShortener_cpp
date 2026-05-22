cmake_minimum_required(VERSION 3.16)

# userver — фреймворк от Яндекса. Используем FetchContent
# потому что userver НЕТ в Conan Center.
include(FetchContent)
FetchContent_Declare(
    userver
    GIT_REPOSITORY https://github.com/userver-framework/userver.git
    GIT_TAG v2.7
    GIT_SHALLOW TRUE
    DOWNLOAD_EXTRACT_TIMESTAMP TRUE
)

# Отключаем ненужные компоненты userver чтобы ускорить сборку
set(USERVER_BUILD_TESTS OFF CACHE BOOL "" FORCE)
set(USERVER_BUILD_SAMPLES OFF CACHE BOOL "" FORCE)
set(USERVER_FEATURE_POSTGRESQL ON CACHE BOOL "" FORCE)
set(USERVER_FEATURE_REDIS OFF CACHE BOOL "" FORCE)
set(USERVER_FEATURE_GRPC OFF CACHE BOOL "" FORCE)
set(USERVER_FEATURE_KAFKA OFF CACHE BOOL "" FORCE)
set(USERVER_FEATURE_CLICKHOUSE OFF CACHE BOOL "" FORCE)
set(USERVER_FEATURE_MONGODB OFF CACHE BOOL "" FORCE)
set(USERVER_FEATURE_RABBITMQ OFF CACHE BOOL "" FORCE)
set(USERVER_FEATURE_ROCKS OFF CACHE BOOL "" FORCE)
set(USERVER_FEATURE_YDB OFF CACHE BOOL "" FORCE)
set(USERVER_FEATURE_TESTSUITE OFF CACHE BOOL "" FORCE)

FetchContent_MakeAvailable(userver)

add_executable(link-service
    src/main.cpp
    src/handlers/create_link.cpp
    src/handlers/get_link.cpp
    src/handlers/delete_link.cpp
    src/repo/link_repo.cpp
)

target_include_directories(link-service PRIVATE
    ${CMAKE_CURRENT_SOURCE_DIR}/src
    ${CMAKE_SOURCE_DIR}/libs/slug
)

target_link_libraries(link-service PRIVATE
    userver::core
    userver::postgresql
    cppshort_slug
    zstd::zstd
)

# Копируем конфигурацию рядом с бинарником
add_custom_command(TARGET link-service POST_BUILD
    COMMAND ${CMAKE_COMMAND} -E copy_directory
    ${CMAKE_CURRENT_SOURCE_DIR}/configs $<TARGET_FILE_DIR:link-service>/configs
)

# --- integration tests (userver testsuite) ---
# Пока не подключаем — нужен Python + pytest
# add_subdirectory(tests)
