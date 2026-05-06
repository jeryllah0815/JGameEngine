file(GLOB_RECURSE CORE_SOURCES "src/*.cpp")
add_executable(core_exe ${CORE_SOURCES})

# 1. Critical Windows/Spdlog Fixes
if(MSVC)
    target_compile_options(core_exe PRIVATE /utf-8)
endif()
target_compile_definitions(core_exe PRIVATE SPDLOG_HEADER_ONLY)

# 2. SDL Setup
set(SDL_TESTS OFF CACHE BOOL "" FORCE)
add_subdirectory(external/SDL)

# 3. Headers and PCH
target_precompile_headers(core_exe PRIVATE src/pch.h)
target_include_directories(core_exe PRIVATE src)
target_include_directories(core_exe SYSTEM PRIVATE external/spdlog/include)

# 4. Linking
target_link_libraries(core_exe PRIVATE SDL3::SDL3)