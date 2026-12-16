file(GLOB_RECURSE EDITOR_SOURCES CONFIGURE_DEPENDS
    "${CMAKE_CURRENT_SOURCE_DIR}/src/*.cpp"
)
# The Editor is the actual .exe
add_executable(JGameEditor ${EDITOR_SOURCES})

# Link the Core DLL
target_link_libraries(JGameEditor PRIVATE core_lib)

# Ensure Editor can find Core's headers
target_include_directories(JGameEditor PRIVATE src)

add_custom_target(JGameEditorAssets
    COMMAND ${CMAKE_COMMAND} -E copy_directory
            "${CMAKE_SOURCE_DIR}/core/assets"
            "$<TARGET_FILE_DIR:JGameEditor>/assets"
    COMMENT "Copying editor assets"
    VERBATIM
)

add_dependencies(JGameEditor JGameEditorAssets)