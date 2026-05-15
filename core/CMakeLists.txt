file(GLOB_RECURSE CORE_SOURCES "src/*.cpp")

add_library(core_lib SHARED 
    ${CORE_SOURCES} 
    "external/volk/volk.c" 
)

set_target_properties(core_lib PROPERTIES WINDOWS_EXPORT_ALL_SYMBOLS OFF)

target_precompile_headers(core_lib PRIVATE 
    "$<$<COMPILE_LANGUAGE:CXX>:${CMAKE_CURRENT_SOURCE_DIR}/src/pch.h>"
)

target_compile_definitions(core_lib PRIVATE CORE_BUILD_DLL)
target_compile_definitions(core_lib PRIVATE SPDLOG_HEADER_ONLY)
target_compile_definitions(core_lib PRIVATE VK_NO_PROTOTYPES)

target_include_directories(core_lib SYSTEM PUBLIC external/spdlog/include)
target_include_directories(core_lib PUBLIC src)
target_include_directories(core_lib PRIVATE 
    "external/volk"
    ${Vulkan_INCLUDE_DIRS}
)

target_link_libraries(core_lib PUBLIC SDL3::SDL3)

set(SDL_TESTS OFF CACHE BOOL "" FORCE)

add_subdirectory(external/SDL)
