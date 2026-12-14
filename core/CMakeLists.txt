# Dependencies
set(SDL_TESTS OFF CACHE BOOL "" FORCE)

set(TINYOBJLOADER_BUILD_TEST_LOADER OFF CACHE BOOL "" FORCE)
set(TINYOBJLOADER_BUILD_OBJ_STICHER OFF CACHE BOOL "" FORCE)
set(TINYOBJLOADER_BUILD_C_LIBRARY OFF CACHE BOOL "" FORCE)
set(TINYOBJLOADER_BUILD_TESS OFF CACHE BOOL "" FORCE)

add_subdirectory(external/SDL)
add_subdirectory(external/glm)
add_subdirectory(external/tinyobjloader)

set_target_properties(tinyobjloader PROPERTIES
    POSITION_INDEPENDENT_CODE ON
)

add_library(mikktspace STATIC
    "${CMAKE_CURRENT_SOURCE_DIR}/external/mikktspace/mikktspace.c"
)

target_include_directories(mikktspace SYSTEM PUBLIC
    "${CMAKE_CURRENT_SOURCE_DIR}/external/mikktspace"
)

set_target_properties(mikktspace PROPERTIES
    POSITION_INDEPENDENT_CODE ON
)

find_library(SHADERC_LIB
    NAMES shaderc_shared shaderc
    HINTS 
        "$ENV{VULKAN_SDK}/lib"
        "$ENV{VULKAN_SDK}/Lib"
        "$ENV{VULKAN_SDK}/lib64"
    REQUIRED
)

# Engine Target
file(GLOB_RECURSE CORE_SOURCES "src/*.cpp")

add_library(core_lib SHARED 
    ${CORE_SOURCES} 
    "${CMAKE_CURRENT_SOURCE_DIR}/external/volk/volk.c" 
)

set_target_properties(core_lib PROPERTIES 
    WINDOWS_EXPORT_ALL_SYMBOLS OFF
)

target_compile_features(core_lib PUBLIC cxx_std_20)

target_compile_definitions(core_lib PRIVATE 
    CORE_BUILD_DLL
    SPDLOG_HEADER_ONLY
    VK_NO_PROTOTYPES
)

# Include Directories

target_include_directories(core_lib
    PUBLIC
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

# Precompiled Headers

target_precompile_headers(core_lib PRIVATE 
    "$<$<COMPILE_LANGUAGE:CXX>:${CMAKE_CURRENT_SOURCE_DIR}/src/pch.h>"
)


set_source_files_properties(
    "${CMAKE_CURRENT_SOURCE_DIR}/src/Graphics/ImageLoader.cpp"
    PROPERTIES SKIP_PRECOMPILE_HEADERS ON
)

# Linking

target_link_libraries(core_lib 
    PUBLIC 
        SDL3::SDL3
        glm::glm
    PRIVATE
        Vulkan::Vulkan
        ${SHADERC_LIB}
        tinyobjloader
        mikktspace
)