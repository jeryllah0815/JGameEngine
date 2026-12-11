---
type: guide
status: implemented
subsystem: build
source_commit: e66743dfb552497bbb4e1f706721a7772c691171
tags:
  - jgameengine
  - build
  - guide
---

# Build and Dependencies

## Targets

CMake requires 3.20+ and sets C++20. `core_lib` is a shared library. `JGameEditor` links it and currently launches [[Application]], which runs the rendering demo. The executable is placed in `build/bin` for Debug and Release too.

Dependencies are SDL3, spdlog (including bundled fmt), volk, GLM, Vulkan, and shaderc. SDL3/spdlog/volk/GLM are Git submodules. Vulkan and shaderc come from the SDK or system development packages. The selected compiler and standard library must support `std::format`.

## Configure and build

```sh
git submodule update --init --recursive
cmake -S . -B build -DCMAKE_BUILD_TYPE=Debug
cmake --build build --config Debug
```

Linux additionally needs SDL's development dependencies for the chosen window platform. On Windows, configure using an appropriate C++ build environment. CMake adds `/utf-8` and `/Zc:preprocessor` for MSVC.

Run from `build/bin`, using `./JGameEditor` on Linux or `.\JGameEditor.exe` in PowerShell. Shared libraries/DLLs must be discoverable by the loader. The current CMake setup does not automatically stage all runtime DLLs beside the executable.

## Assets and source discovery

`JGameEditorAssets` copies `core/assets` into the executable directory on each build. [[VulkanShader]] is loaded at runtime using `assets/shaders/Basic.glsl`; this is why the working directory matters. Source deletion does not automatically delete an old copied asset.

Core/editor `.cpp` files are collected with CMake globbing without `CONFIGURE_DEPENDS` on those source lists. Reconfigure CMake after adding new source files such as [[Planned VulkanImage]].

## Documentation checks

From the repository root:

```sh
python docs/tools/validate_obsidian.py
```

[[Obsidian Guide]] explains graph settings. Documentation validation is separate from Vulkan runtime validation via [[VulkanValidator]].

## Source

- [`CMakeLists.txt`](https://github.com/jeryllah0815/JGameEngine/blob/e66743dfb552497bbb4e1f706721a7772c691171/CMakeLists.txt)
- [`core/CMakeLists.txt`](https://github.com/jeryllah0815/JGameEngine/blob/e66743dfb552497bbb4e1f706721a7772c691171/core/CMakeLists.txt)
- [`editor/CMakeLists.txt`](https://github.com/jeryllah0815/JGameEngine/blob/e66743dfb552497bbb4e1f706721a7772c691171/editor/CMakeLists.txt)
- [`.gitmodules`](https://github.com/jeryllah0815/JGameEngine/blob/e66743dfb552497bbb4e1f706721a7772c691171/.gitmodules)
- [`editor/src/Editor.cpp`](https://github.com/jeryllah0815/JGameEngine/blob/e66743dfb552497bbb4e1f706721a7772c691171/editor/src/Editor.cpp)
