cmake_minimum_required(VERSION 3.16)

add_executable(link-service
    src/main.cpp
    src/handlers/create_link.cpp
    src/handlers/get_link.cpp
    src/handlers/delete_link.cpp
    src/middleware/jwt_auth.cpp
    src/middleware/jwt_auth_middleware.cpp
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

add_custom_command(TARGET link-service POST_BUILD
    COMMAND ${CMAKE_COMMAND} -E copy_directory
    ${CMAKE_CURRENT_SOURCE_DIR}/configs $<TARGET_FILE_DIR:link-service>/configs
)
