---
type: system
status: implemented
subsystem: build
source_commit: e027579d0c0cb4d3f9aeb7715ead6ed54f089f8b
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
| GLM | [[Math and Coordinates]] |
| tinyobjloader, MikkTSpace, stb_image | [[Asset Pipeline]] |

On Linux keep filename case exact, including `VulkanSwapchain.h`. A Debug run needs the Khronos validation layer. See [[Milestone Checks]] for a smoke test and [[Obsidian Guide]] for maintenance.

## Source

- [CMakeLists.txt](https://github.com/jeryllah0815/JGameEngine/blob/e027579d0c0cb4d3f9aeb7715ead6ed54f089f8b/CMakeLists.txt)
- [core/CMakeLists.txt](https://github.com/jeryllah0815/JGameEngine/blob/e027579d0c0cb4d3f9aeb7715ead6ed54f089f8b/core/CMakeLists.txt)
- [editor/CMakeLists.txt](https://github.com/jeryllah0815/JGameEngine/blob/e027579d0c0cb4d3f9aeb7715ead6ed54f089f8b/editor/CMakeLists.txt)
