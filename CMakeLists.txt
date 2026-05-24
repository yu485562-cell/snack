cmake_minimum_required(VERSION 3.16)

project(c_snake_terminal C)

set(CMAKE_C_STANDARD 11)
set(CMAKE_C_STANDARD_REQUIRED ON)
set(CMAKE_C_EXTENSIONS OFF)

add_executable(snake
    src/main.c
    src/game.c
    src/snake.c
    src/platform.c
    src/score.c
)

target_include_directories(snake PRIVATE include)

if (MSVC)
    target_compile_options(snake PRIVATE /W4 /utf-8)
else()
    target_compile_options(snake PRIVATE -Wall -Wextra -pedantic)
endif()
