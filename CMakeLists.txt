cmake_minimum_required(VERSION 4.4)
project(OpenEqu)

set(CMAKE_CXX_STANDARD 20)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

include(FetchContent)

set(wxBUILD_SHARED OFF CACHE BOOL "" FORCE)
set(wxBUILD_SAMPLES OFF CACHE BOOL "" FORCE)
set(wxBUILD_TESTS OFF CACHE BOOL "" FORCE)
set(CMAKE_POLICY_VERSION_MINIMUM 3.10 CACHE STRING "" FORCE)

FetchContent_Declare(
        wxWidgets
        GIT_REPOSITORY https://github.com/wxWidgets/wxWidgets.git
        GIT_TAG        v3.2.6
        GIT_SHALLOW    TRUE
)
FetchContent_MakeAvailable(wxWidgets)

add_executable(open-equ WIN32
        src/main.cpp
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
        src/io/equation_io.hpp)

target_include_directories(open-equ PRIVATE src)
target_link_libraries(open-equ PRIVATE madjson wx::core wx::base)