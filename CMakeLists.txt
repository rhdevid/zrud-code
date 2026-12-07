cmake_minimum_required(VERSION 3.10)
project(ZrudCode VERSION 1.0.0 LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)

add_executable(zrudc
    src/main.cpp
    src/lexer.cpp
    src/parser.cpp
    src/codegen.cpp
)

target_include_directories(zrudc PRIVATE include)
target_compile_options(zrudc PRIVATE -Wall -Wextra -O2)
