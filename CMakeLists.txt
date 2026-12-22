cmake_minimum_required(VERSION 3.16)
project(uart_protocol_parser C)

set(CMAKE_C_STANDARD 11)
set(CMAKE_C_STANDARD_REQUIRED ON)

add_executable(test_parser
    app/ring_buffer.c
    app/frame_parser.c
    tests/test_parser.c
)

target_include_directories(test_parser PRIVATE app)
target_compile_options(test_parser PRIVATE -Wall -Wextra -Werror -Wpedantic)
