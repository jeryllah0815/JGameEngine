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

find_package(Vulkan REQUIRED)

if(MSVC)
    add_compile_options(/utf-8 /Zc:preprocessor)
endif()

add_subdirectory(core)
add_subdirectory(editor)

include(CTest)

if(BUILD_TESTING)
     add_executable(JGameECSTests
        tests/ECS/Main.cpp
        tests/ECS/RegistryTests.cpp
        tests/ECS/EntityTests.cpp
        tests/ECS/ComponentStorageTests.cpp
        tests/ECS/QueryTests.cpp
        tests/ECS/MotionSystemTests.cpp
        tests/ECS/CommandBufferTests.cpp
        tests/ECS/EditContextTests.cpp
        core/src/ECS/ComponentType.cpp
    )

    target_include_directories(JGameECSTests PRIVATE
        core/src
        tests
    )

    target_compile_features(JGameECSTests PRIVATE
        cxx_std_23
    )

    target_compile_definitions(JGameECSTests PRIVATE
        JGE_ECS_STANDALONE
    )

    add_test(
        NAME ECS.Registry
        COMMAND JGameECSTests
    )
endif()

option(
    JGE_BUILD_ECS_BENCHMARKS
    "Build standalone ECS benchmarks"
    OFF
)

if(JGE_BUILD_ECS_BENCHMARKS)
    add_executable(JGameECSBenchmarks
        benchmarks/ECS/Main.cpp
        benchmarks/ECS/StorageBenchmarks.cpp
        benchmarks/ECS/QueryBenchmarks.cpp
        benchmarks/ECS/RegistryBenchmarks.cpp
        benchmarks/ECS/EditContextBenchmarks.cpp
        core/src/ECS/ComponentType.cpp
    )

    target_include_directories(JGameECSBenchmarks PRIVATE
        core/src
        benchmarks
    )

    target_compile_features(JGameECSBenchmarks PRIVATE
        cxx_std_23
    )

    target_compile_definitions(JGameECSBenchmarks PRIVATE
        JGE_ECS_STANDALONE
        "$<$<CONFIG:Release>:JGE_ECS_BENCHMARK_RELEASE>"
    )
endif()
