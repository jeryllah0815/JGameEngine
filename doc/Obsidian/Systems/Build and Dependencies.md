---
type: system
status: implemented
subsystem: build
source_commit: 824db8f461624149f05616e488c13f7c1dcd1824
tags:
  - jgameengine
  - build
  - system
---

# Build and Dependencies

Build from the repository root with CMake 3.20 or newer, a C++23 toolchain with `std::format` support, a C compiler, Vulkan development files and shaderc. The MSVC build uses `/utf-8` and `/Zc:preprocessor`. Initialize the pinned submodules before configuring.

```sh
git submodule update --init --recursive
cmake -S . -B build -DCMAKE_BUILD_TYPE=Debug
cmake --build build --config Debug --target JGameEditor --parallel
```

Use `--config Debug` for multi-configuration generators. Start the executable with its output directory as the working directory. `JGameEditorAssets` copies `core/assets` beside the executable. Check that `assets/shaders/Light.glsl`, `assets/models/horse.obj` and both horse TGA files exist there. [[Logger]] also uses a relative path.

| Target or library | Role |
| --- | --- |
| `JGameEditor` | [[EditorApplication]], [[DemoScene]] and panels |
| `core_lib` | Shared engine library, SDL3, Vulkan, Volk, shaderc and spdlog |
| `imgui` | Shared Dear ImGui build with SDL3 and Vulkan backends |
| `implot` | Static editor dependency fetched at v1.1 even when profiling is disabled |
| `Tracy::TracyClient` | Optional shared client fetched at v0.15.1 and linked publicly by `core_lib` |
| GLM | [[Math and Coordinates]] |
| tinyobjloader, MikkTSpace, stb_image | [[Asset Pipeline]] |

The executable opts into SDL main callbacks in `editor/src/Editor.cpp`. Keep `SDL_MAIN_USE_CALLBACKS` before `SDL3/SDL_main.h` in that entry translation unit. See [[Application Lifecycle]].

On Linux keep filename case exact, including `VulkanSwapchain.h`. A Debug run needs the Khronos validation layer. See [[Milestone Checks]] for a smoke test and [[Obsidian Guide]] for maintenance.

## Profiling options

Both switches default to OFF in a fresh build directory. CMake remembers cached values. Set both explicitly when comparing configurations. FetchContent needs access to the dependency archives on the first configure unless already supplied locally.

| `JGE_ENABLE_INTERNAL_PROFILER` | `JGE_ENABLE_TRACY` | Result |
| --- | --- | --- |
| OFF | OFF | Instrumentation macros compile away. The panel shows a configuration hint |
| ON | OFF | Internal history and [[ProfilerPanel]] only |
| OFF | ON | External Tracy zones and frame marks. The panel shows the hint |
| ON | ON | Both paths active independently |

For the in-editor workflow, set these cache entries in VS Code CMake Tools or run the following from the repository root.

```sh
cmake -S . -B build -DJGE_ENABLE_INTERNAL_PROFILER=ON -DJGE_ENABLE_TRACY=OFF
cmake --build build --config Debug --target JGameEditor --parallel
```

To add Tracy, switch `JGE_ENABLE_TRACY` to ON, reconfigure and rebuild. The client runs on demand with localhost connections only and discovery broadcasts disabled. Use a matching Tracy viewer and connect directly to `127.0.0.1`. See [[CPU Profiling]] for the two capture paths.

## Source

- [CMakeLists.txt](https://github.com/jeryllah0815/JGameEngine/blob/824db8f461624149f05616e488c13f7c1dcd1824/CMakeLists.txt)
- [core/CMakeLists.txt](https://github.com/jeryllah0815/JGameEngine/blob/824db8f461624149f05616e488c13f7c1dcd1824/core/CMakeLists.txt)
- [editor/CMakeLists.txt](https://github.com/jeryllah0815/JGameEngine/blob/824db8f461624149f05616e488c13f7c1dcd1824/editor/CMakeLists.txt)
- [editor/src/Editor.cpp](https://github.com/jeryllah0815/JGameEngine/blob/824db8f461624149f05616e488c13f7c1dcd1824/editor/src/Editor.cpp)

## Standalone ECS targets

JGE_BUILD_ENGINE defaults to ON. Set it to OFF to omit Vulkan discovery, core and editor dependencies. BUILD_TESTING controls JGameECSTests through CTest. JGE_BUILD_ECS_BENCHMARKS defaults to OFF and independently controls JGameECSBenchmarks.

cmake/JGameECS.cmake adds the ECS include directory, C++23, JGE_ECS_STANDALONE and exactly one ComponentType.cpp to each standalone executable. The test and benchmark subdirectories own their source lists. These executables do not link core_lib. Engine clients continue using the exported central registration function through core_lib.

```sh
cmake -S . -B build-ecs-debug -DJGE_BUILD_ENGINE=OFF -DBUILD_TESTING=ON -DCMAKE_BUILD_TYPE=Debug
cmake --build build-ecs-debug --target JGameECSTests
ctest --test-dir build-ecs-debug --output-on-failure
cmake -S . -B build-ecs-release -DJGE_BUILD_ENGINE=OFF -DBUILD_TESTING=ON -DJGE_BUILD_ECS_BENCHMARKS=ON -DCMAKE_BUILD_TYPE=Release
cmake --build build-ecs-release
ctest --test-dir build-ecs-release --output-on-failure
```

With a Visual Studio multi-configuration generator, use --config Debug or --config Release and pass -C to CTest. The configured executable output is build-directory/bin for both configurations, so rebuilding a different configuration can replace that executable. Separate build directories avoid ambiguity. See [[ECS System]], [[ECS Benchmarks]] and [[ECS Verification]].
