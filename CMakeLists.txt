cmake_minimum_required(VERSION 4.4)
project(OpenEqu)

set(CMAKE_CXX_STANDARD 20)

add_executable(open-equ src/main.cpp
        src/expression.cpp
        src/expression.hpp)
target_link_libraries(open-equ PRIVATE madjson)
