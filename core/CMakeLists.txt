# ── Core Vendors ─────────────────────────────
set(SDL_SHARED ON  CACHE BOOL "" FORCE)
set(SDL_STATIC OFF CACHE BOOL "" FORCE)
set(SDL_TEST_LIBRARY OFF CACHE BOOL "" FORCE)

add_subdirectory(vendor/SDL)

# ── Core ─────────────────────────────────────
file(GLOB_RECURSE CORE_SOURCES 
    "src/*.cpp"
    "src/*.h"
)

#add_library(JGE_Core SHARED ${CORE_SOURCES})
add_executable(JGE_Core ${CORE_SOURCES})

target_precompile_headers(JGE_Core PRIVATE pch.h)

target_include_directories(JGE_Core PUBLIC
    ${CMAKE_CURRENT_SOURCE_DIR}        # exposes pch.h
    ${CMAKE_CURRENT_SOURCE_DIR}/src    # exposes core headers to editor
)

target_link_libraries(JGE_Core PRIVATE
    SDL3::SDL3
)

#target_compile_definitions(JGE_Core PRIVATE JGE_BUILD_DLL)