cmake_minimum_required(VERSION 3.20)
project(JGameEngine VERSION 0.1.0)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

file(GLOB_RECURSE SOURCES 
    "core/src/*.cpp"
    "core/src/*.h"
)

add_executable(JGameEngine ${SOURCES})

target_precompile_headers(JGameEngine PRIVATE Core/pch.h)

target_include_directories(JGameEngine PRIVATE
    Core
    Core/src
)