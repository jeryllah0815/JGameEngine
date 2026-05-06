file(GLOB_RECURSE EDITOR_SOURCES "src/*.cpp")

# The Editor is the actual .exe
add_executable(JGameEditor ${EDITOR_SOURCES})

# Link the Core DLL
target_link_libraries(JGameEditor PRIVATE core_lib)

# Ensure Editor can find Core's headers
target_include_directories(JGameEditor PRIVATE src)