cmake_minimum_required(VERSION 4.4)
project(OpenEqu)

set(CMAKE_CXX_STANDARD 20)

add_executable(open-equ src/main.cpp
        src/ast/expression.cpp
        src/ast/expression.hpp
        src/ast/symbol.cpp
        src/ast/binary_op.cpp
        src/json/json_helpers.hpp
        src/ast/serializer.cpp
        src/ast/serializer.hpp
        src/ast/equation.cpp
        src/ast/equation.hpp
        src/io/file_utils.cpp
        src/io/file_utils.hpp
        src/io/equation_io.cpp
        src/io/equation_io.hpp
        src/ast/unit.cpp
        src/ast/unit.hpp)
target_link_libraries(open-equ PRIVATE madjson)
