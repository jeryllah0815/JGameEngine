---
type: system
status: implemented
subsystem: build
source_commit: 65919caa53016e43f2d040fc09d3c833cd3f4b57
tags:
  - jgameengine
  - build
  - system
---

# Build and Dependencies

Build from the repository root with CMake 3.20 or newer, a C++20 toolchain with `std::format` support, a C compiler, Vulkan development files and shaderc. The MSVC build uses `/utf-8` and `/Zc:preprocessor`. Initialize the pinned submodules before configuring.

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

- [CMakeLists.txt](https://github.com/jeryllah0815/JGameEngine/blob/65919caa53016e43f2d040fc09d3c833cd3f4b57/CMakeLists.txt)
- [core/CMakeLists.txt](https://github.com/jeryllah0815/JGameEngine/blob/65919caa53016e43f2d040fc09d3c833cd3f4b57/core/CMakeLists.txt)
- [editor/CMakeLists.txt](https://github.com/jeryllah0815/JGameEngine/blob/65919caa53016e43f2d040fc09d3c833cd3f4b57/editor/CMakeLists.txt)
