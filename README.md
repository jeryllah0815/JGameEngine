# JGameEngine
JGameEngine is my personal C++ game engine project, built in my free time. 
I am using it to learn more about graphics programming, engine architecture, and how the different parts of a game engine fit together.

I'm currently working on the Vulkan renderer. Updates will happen every now and then when I have time, i.e, school holidays
There isn't a fixed release schedule or a stable API yet.

Fortunately/Unfortunately as of Dec 4 2026, I've started using AI alongside documentation and tutorials to help with explanations, debugging, and implementation ideas, including code suggestions. 
I work through and implement changes myself, with the aim of understanding how the engine works as I build it.
I do not wish to purely vibecode this, especially without knowing what im putting in.

I probably used AI earlier at some point, but not at a high level. Or like not for code? Idk I kinda forgot.

## Current state
Main:
Just runs...

Dev:
The engine currently runs a small demo: a coloured square rotating in front of a perspective camera.

The foundation includes:
- An application loop, SDL3 windowing, keyboard and mouse input, and event dispatch.
- Vulkan device selection, swapchain creation and recreation, render passes, and framebuffers.
- Graphics pipelines and GLSL shader compilation through shaderc.
- Vertex and index buffers uploaded through staging buffers.
- Uniform buffers and descriptor sets for model, view, and projection matrices.
- Command recording, submission, and frame synchronization.
- Basic math helpers backed by GLM, logging, and assertions.

Development is primarily on Windows, with Linux builds and rendering also tested during development.

## Where I want to take it
The immediate focus is getting the rendering foundation working and keeping the Vulkan code split into manageable components. Vulkan is the only graphics backend implemented so far. 
Over time, I want the renderer interfaces to support other graphics APIs without tying scene and game code to Vulkan.

Some things I want to work on next:
- Multiple frames in flight.
- Textures, 3D geometry, depth testing, and lighting.
- Meshes, materials, and a separate camera system.
- Moving demo content and animation out of the Vulkan context.
- Rendering a scene into an editor viewport.
- A dockable editor UI.
- Scene management, ECS, file and asset handling, and eventually scripting.

These are directions for the project, rather than a release plan.

## Building
Active development is on the `dev` branch.

You will need:
- A C++20 compiler and standard library, including support for `std::format`.
- CMake 3.20 or newer and a compatible build tool.
- The Vulkan SDK, including shaderc, and a working Vulkan driver.
- Git with submodule support.
- On Linux, the development packages needed by SDL3 for your windowing platform.

SDL3, spdlog, volk, and GLM are included as Git submodules.

AI Generated these commands so use with caution :p
```sh
git clone --branch dev --recurse-submodules https://github.com/jeryllah0815/JGameEngine.git
cd JGameEngine
cmake -S . -B build -DCMAKE_BUILD_TYPE=Debug
cmake --build build --config Debug
```

For an existing checkout, initialize the dependencies with:
```sh
git submodule update --init --recursive
```

The executable is written to `build/bin`. Run it from that directory so it can find `assets/shaders/Basic.glsl`:
```sh
cd build/bin
./JGameEditor
```

On Windows, run `.\JGameEditor.exe` instead. The required runtime DLLs, including `core_lib.dll`, SDL3, and shaderc, must be available beside the executable or through `PATH`.

## Project layout
```text
core/
  assets/        Shaders and engine assets
  external/      Third-party submodules
  src/
    Core/        Application, windowing, and input
    Debug/       Logging and assertions
    Events/      Event types and dispatch
    Graphics/    Rendering interfaces and Vulkan implementation
    Math/        Math types and matrix helpers
editor/
  src/           Executable entry point; currently runs the rendering demo
```

## References
The Vulkan implementation has been developed with guidance from [Vulkan Tutorial](https://vulkan-tutorial.com/), alongside the [Vulkan documentation](https://docs.vulkan.org/).
The tutorial's example listings in its `code` directory are published under CC0; its written content uses CC BY-SA 4.0. See the [tutorial's license information](https://github.com/Overv/VulkanTutorial#license).

## License
No project-wide license has been added for my original code yet. Public availability does not grant a general license to reuse, modify, or redistribute that code.
Third-party libraries and any incorporated third-party code remain subject to their respective licenses and notices.
