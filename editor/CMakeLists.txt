# ------------------------------------------------------------------------------
# ImPlot
# ------------------------------------------------------------------------------

include(FetchContent)

if(POLICY CMP0135)
    cmake_policy(SET CMP0135 NEW)
endif()

FetchContent_Declare(implot
    URL https://codeload.github.com/epezent/implot/tar.gz/refs/tags/v1.1
    URL_HASH SHA256=f13e1e111db2df1687e1568644429c2184eb5115867dc76bb0a8bd17a2e72ae8
)

FetchContent_MakeAvailable(implot)

add_library(implot STATIC
    "${implot_SOURCE_DIR}/implot.cpp"
    "${implot_SOURCE_DIR}/implot_items.cpp"
)

target_compile_features(implot PUBLIC cxx_std_20)

target_include_directories(implot SYSTEM
    PUBLIC
        "${implot_SOURCE_DIR}"
)

target_link_libraries(implot PUBLIC
    imgui
)

# ------------------------------------------------------------------------------
# Editor
# ------------------------------------------------------------------------------

file(GLOB_RECURSE EDITOR_SOURCES CONFIGURE_DEPENDS
    "${CMAKE_CURRENT_SOURCE_DIR}/src/*.cpp"
)

add_executable(JGameEditor ${EDITOR_SOURCES})

target_link_libraries(JGameEditor PRIVATE
    core_lib
    implot
)

target_include_directories(JGameEditor PRIVATE
    src
)

# ------------------------------------------------------------------------------
# Editor Assets
# ------------------------------------------------------------------------------

add_custom_target(JGameEditorAssets
    COMMAND ${CMAKE_COMMAND} -E copy_directory
            "${CMAKE_SOURCE_DIR}/core/assets"
            "$<TARGET_FILE_DIR:JGameEditor>/assets"
    COMMENT "Copying editor assets"
    VERBATIM
)

add_dependencies(JGameEditor JGameEditorAssets)
