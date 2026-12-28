cmake_minimum_required(VERSION 3.20)
project(JGameEngine VERSION 1.0 LANGUAGES C CXX)

set(CMAKE_CXX_STANDARD 20)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)
set(CMAKE_EXPORT_COMPILE_COMMANDS ON)

set(CMAKE_RUNTIME_OUTPUT_DIRECTORY ${CMAKE_BINARY_DIR}/bin)
set(CMAKE_RUNTIME_OUTPUT_DIRECTORY_DEBUG ${CMAKE_BINARY_DIR}/bin)
set(CMAKE_RUNTIME_OUTPUT_DIRECTORY_RELEASE ${CMAKE_BINARY_DIR}/bin)

option(JGE_ENABLE_TRACY "Enable Tracy CPU profiling" OFF)
option(JGE_ENABLE_INTERNAL_PROFILER "Enable internal CPU profiling" OFF)

option(
    JGE_BUILD_ENGINE
    "Build the core graphics library and editor"
    ON
)

option(
    JGE_BUILD_ECS_BENCHMARKS
    "Build standalone ECS benchmarks"
    OFF
)

if(MSVC)
    add_compile_options(/utf-8 /Zc:preprocessor)
endif()

if(JGE_BUILD_ENGINE)
    find_package(Vulkan REQUIRED)

    add_subdirectory(core)
    add_subdirectory(editor)
endif()

include(CTest)

include(
    "${CMAKE_CURRENT_SOURCE_DIR}/cmake/JGameECS.cmake"
)

if(BUILD_TESTING)
    add_subdirectory(tests/ECS)
endif()

if(JGE_BUILD_ECS_BENCHMARKS)
    add_subdirectory(benchmarks/ECS)
endif()
