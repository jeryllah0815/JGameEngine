add_executable(JGameECSBenchmarks
    Main.cpp
    StorageBenchmarks.cpp
    QueryBenchmarks.cpp
    RegistryBenchmarks.cpp
    EditContextBenchmarks.cpp
)

jge_configure_standalone_ecs_target(JGameECSBenchmarks)

target_include_directories(JGameECSBenchmarks PRIVATE
    "${CMAKE_CURRENT_SOURCE_DIR}/.."
)

target_compile_definitions(JGameECSBenchmarks PRIVATE
    "$<$<CONFIG:Release>:JGE_ECS_BENCHMARK_RELEASE>"
)
