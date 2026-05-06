file(GLOB_RECURSE CORE_SOURCES "src/*.cpp")
add_library(core_lib SHARED ${CORE_SOURCES})

set_target_properties(core_lib PROPERTIES WINDOWS_EXPORT_ALL_SYMBOLS ON)
target_compile_definitions(core_lib PRIVATE CORE_BUILD_DLL)

# 1. Critical Windows/Spdlog Fixes
target_compile_definitions(core_lib PRIVATE SPDLOG_HEADER_ONLY)

# 2. SDL Setup
set(SDL_TESTS OFF CACHE BOOL "" FORCE)
add_subdirectory(external/SDL)

# 3. Headers and PCH
target_precompile_headers(core_lib PRIVATE src/pch.h)
target_include_directories(core_lib PUBLIC src)
target_include_directories(core_lib SYSTEM PUBLIC external/spdlog/include)

# 4. Linking
target_link_libraries(core_lib PUBLIC SDL3::SDL3)