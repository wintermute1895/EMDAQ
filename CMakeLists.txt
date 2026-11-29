cmake_minimum_required(VERSION 3.16)
project(emdaq VERSION 0.1.0 LANGUAGES C)

set(CMAKE_C_STANDARD 11)
set(CMAKE_C_STANDARD_REQUIRED ON)

add_library(emdaq_core STATIC
    src/core/engine.c
)

target_include_directories(emdaq_core
    PUBLIC
        $<BUILD_INTERFACE:${CMAKE_CURRENT_SOURCE_DIR}/include>
)

target_compile_options(emdaq_core PRIVATE
    -Wall
    -Wextra
)
