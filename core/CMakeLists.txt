# ------------------------------------------------------------------------------
# External dependencies
# ------------------------------------------------------------------------------

# SDL
set(SDL_TESTS OFF CACHE BOOL "" FORCE)

add_subdirectory(external/SDL)

# GLM
add_subdirectory(external/glm)

# TinyObjLoader
set(TINYOBJLOADER_BUILD_TEST_LOADER OFF CACHE BOOL "" FORCE)
set(TINYOBJLOADER_BUILD_OBJ_STICHER OFF CACHE BOOL "" FORCE)
set(TINYOBJLOADER_BUILD_C_LIBRARY OFF CACHE BOOL "" FORCE)
set(TINYOBJLOADER_BUILD_TESS OFF CACHE BOOL "" FORCE)

add_subdirectory(external/tinyobjloader)

set_target_properties(tinyobjloader PROPERTIES
    POSITION_INDEPENDENT_CODE ON
)

# MikkTSpace
add_library(mikktspace STATIC
    "${CMAKE_CURRENT_SOURCE_DIR}/external/mikktspace/mikktspace.c"
)

target_include_directories(mikktspace SYSTEM PUBLIC
    "${CMAKE_CURRENT_SOURCE_DIR}/external/mikktspace"
)

set_target_properties(mikktspace PROPERTIES
    POSITION_INDEPENDENT_CODE ON
)

# Shaderc
find_library(SHADERC_LIB
    NAMES
        shaderc_shared
        shaderc

    HINTS
        "$ENV{VULKAN_SDK}/lib"
        "$ENV{VULKAN_SDK}/Lib"
        "$ENV{VULKAN_SDK}/lib64"

    REQUIRED
)

# ------------------------------------------------------------------------------
# Dear ImGui
# ------------------------------------------------------------------------------

set(IMGUI_DIR "${CMAKE_CURRENT_SOURCE_DIR}/external/imgui")

add_library(imgui SHARED
    "${IMGUI_DIR}/imgui.cpp"
    "${IMGUI_DIR}/imgui_draw.cpp"
    "${IMGUI_DIR}/imgui_tables.cpp"
    "${IMGUI_DIR}/imgui_widgets.cpp"
    "${IMGUI_DIR}/imgui_demo.cpp"

    "${IMGUI_DIR}/backends/imgui_impl_sdl3.cpp"
    "${IMGUI_DIR}/backends/imgui_impl_vulkan.cpp"
)

target_compile_features(imgui PUBLIC cxx_std_20)

target_include_directories(imgui SYSTEM
    PUBLIC
        "${IMGUI_DIR}"
        "${IMGUI_DIR}/backends"

    PRIVATE
        ${Vulkan_INCLUDE_DIRS}
)

# Load Vulkan functions explicitly during backend initialization.
target_compile_definitions(imgui PUBLIC
    IMGUI_IMPL_VULKAN_NO_PROTOTYPES
)

# Export ImGui and backend functions from the Windows DLL.
if(WIN32)
    target_compile_definitions(imgui
        PRIVATE
            "IMGUI_API=__declspec(dllexport)"

        INTERFACE
            "IMGUI_API=__declspec(dllimport)"
    )
endif()

target_link_libraries(imgui PRIVATE
    SDL3::SDL3
)

# ------------------------------------------------------------------------------
# Engine target
# ------------------------------------------------------------------------------

file(GLOB_RECURSE CORE_SOURCES CONFIGURE_DEPENDS
    "${CMAKE_CURRENT_SOURCE_DIR}/src/*.cpp"
)

add_library(core_lib SHARED
    ${CORE_SOURCES}
    "${CMAKE_CURRENT_SOURCE_DIR}/external/volk/volk.c"
)

set_target_properties(core_lib PROPERTIES
    WINDOWS_EXPORT_ALL_SYMBOLS OFF
)

target_compile_features(core_lib PUBLIC cxx_std_23)

# ------------------------------------------------------------------------------
# Tracy Profiler
# ------------------------------------------------------------------------------

if(JGE_ENABLE_TRACY)
    include(FetchContent)

    set(TRACY_ENABLE ON)
    set(TRACY_STATIC OFF)
    set(TRACY_ON_DEMAND ON)
    set(TRACY_ONLY_LOCALHOST ON)
    set(TRACY_NO_BROADCAST ON)

    if(POLICY CMP0135)
        cmake_policy(SET CMP0135 NEW)
    endif()

    FetchContent_Declare(tracy
        URL https://codeload.github.com/wolfpld/tracy/tar.gz/refs/tags/v0.15.1
        URL_HASH SHA256=a76f40ad734dcbf1f0fcb9b010b20be7aa61799ccd1f0cfd9204d741055625a4
    )

    FetchContent_MakeAvailable(tracy)

    target_link_libraries(core_lib PUBLIC Tracy::TracyClient)
endif()

if(JGE_ENABLE_INTERNAL_PROFILER)
    target_compile_definitions(core_lib PUBLIC
        JGE_ENABLE_INTERNAL_PROFILER
    )
endif()

target_compile_definitions(core_lib PRIVATE
    CORE_BUILD_DLL
    SPDLOG_HEADER_ONLY
    VK_NO_PROTOTYPES
)

# ------------------------------------------------------------------------------
# Include directories
# ------------------------------------------------------------------------------

target_include_directories(core_lib PUBLIC
    "${CMAKE_CURRENT_SOURCE_DIR}/src"
)

target_include_directories(core_lib SYSTEM
    PUBLIC
        "${CMAKE_CURRENT_SOURCE_DIR}/external/spdlog/include"

    PRIVATE
        "${CMAKE_CURRENT_SOURCE_DIR}/external/volk"
        "${CMAKE_CURRENT_SOURCE_DIR}/external/stb"
        ${Vulkan_INCLUDE_DIRS}
)

# ------------------------------------------------------------------------------
# Precompiled headers
# ------------------------------------------------------------------------------

target_precompile_headers(core_lib PRIVATE
    "$<$<COMPILE_LANGUAGE:CXX>:${CMAKE_CURRENT_SOURCE_DIR}/src/pch.h>"
)

set_source_files_properties(
    "${CMAKE_CURRENT_SOURCE_DIR}/src/Graphics/ImageLoader.cpp"
    PROPERTIES
        SKIP_PRECOMPILE_HEADERS ON
)

# ------------------------------------------------------------------------------
# Linking
# ------------------------------------------------------------------------------

target_link_libraries(core_lib
    PUBLIC
        SDL3::SDL3
        glm::glm
        imgui

    PRIVATE
        Vulkan::Vulkan
        "${SHADERC_LIB}"
        tinyobjloader
        mikktspace
)
