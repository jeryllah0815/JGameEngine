file(GLOB_RECURSE CORE_SOURCES "src/*.cpp")

add_library(core_lib SHARED 
    ${CORE_SOURCES} 
    "external/volk/volk.c" 
)

set_target_properties(core_lib PROPERTIES WINDOWS_EXPORT_ALL_SYMBOLS OFF)

target_precompile_headers(core_lib PRIVATE 
    "$<$<COMPILE_LANGUAGE:CXX>:${CMAKE_CURRENT_SOURCE_DIR}/src/pch.h>"
)

target_compile_definitions(core_lib PRIVATE 
    CORE_BUILD_DLL
    SPDLOG_HEADER_ONLY
    VK_NO_PROTOTYPES
)

target_include_directories(core_lib
    SYSTEM PUBLIC 
        external/spdlog/include
        
    PUBLIC 
        src
        
    PRIVATE 
        external/volk
        external/stb
        ${Vulkan_INCLUDE_DIRS}
)

find_library(SHADERC_LIB
    NAMES shaderc_shared shaderc
    HINTS "$ENV{VULKAN_SDK}/lib"
)

add_subdirectory(external/SDL)
add_subdirectory(external/glm)

target_link_libraries(core_lib 
    PUBLIC 
        SDL3::SDL3
        glm::glm
    PRIVATE
        Vulkan::Vulkan
        ${SHADERC_LIB}
)
set(SDL_TESTS OFF CACHE BOOL "" FORCE)

set_source_files_properties(
    "${CMAKE_CURRENT_SOURCE_DIR}/src/Graphics/ImageLoader.cpp"
    PROPERTIES SKIP_PRECOMPILE_HEADERS ON
)