add_executable(JGameECSTests
    Main.cpp
    RegistryTests.cpp
    EntityTests.cpp
    ComponentStorageTests.cpp
    QueryTests.cpp
    MotionSystemTests.cpp
    CommandBufferTests.cpp
    EditContextTests.cpp
    SceneTests.cpp
)

jge_configure_standalone_ecs_target(JGameECSTests)

target_include_directories(JGameECSTests PRIVATE
    "${CMAKE_CURRENT_SOURCE_DIR}/.."
)

add_test(
    NAME ECS.Registry
    COMMAND JGameECSTests
)
