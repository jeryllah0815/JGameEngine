file(GLOB_RECURSE CORE_SOURCES "src/*.cpp")

add_executable(core_exe ${CORE_SOURCES})

# Point this to the folder inside vendor that has the submodule's CMakeLists.txt
add_subdirectory(external/SDL)

target_precompile_headers(core_exe PRIVATE src/pch.h)

target_include_directories(core_exe PRIVATE src)
target_include_directories(core_exe SYSTEM PRIVATE external/spdlog/include)

# Link the target produced by the submodule (check the submodule's docs for the name)
target_link_libraries(core_exe PRIVATE SDL3::SDL3)