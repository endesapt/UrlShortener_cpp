cmake_minimum_required(VERSION 3.16)

add_executable(auth-service
    src/main.cpp
    src/handlers/login.cpp
)

target_include_directories(auth-service PRIVATE
    ${CMAKE_CURRENT_SOURCE_DIR}/src
)

target_link_libraries(auth-service PRIVATE
    userver::core
    OpenSSL::Crypto
    zstd::zstd
)

add_custom_command(TARGET auth-service POST_BUILD
    COMMAND ${CMAKE_COMMAND} -E copy_directory
    ${CMAKE_CURRENT_SOURCE_DIR}/configs $<TARGET_FILE_DIR:auth-service>/configs
)
