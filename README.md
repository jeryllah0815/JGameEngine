# JGameEngine

JGameEngine is my personal C++ game engine project that I work on in my free time.

I started this project to learn more about graphics programming, engine architecture, and how the different systems of a game engine work together. I also wanted to take on the challenge of building my own engine from scratch.

Development happens whenever I have the time, mostly during school holidays or whenever I feel like working on it. There isn't a fixed release schedule or a stable API yet.

## A note on AI usage

Fortunately/Unfortunately, as of 4 December 2026, I've started using AI alongside documentation and tutorials to assist me with explanations, debugging, architectural discussions, code reviews, and implementation ideas, including code suggestions.

I still work through and implement changes myself, with the aim of understanding how everything works as I build it. I also use AI to assist with documentation and repetitive cleanup tasks.

I don't intend to purely vibe code this project without understanding what I'm putting into it. A large part of why I'm making this engine in the first place is to learn.

I've probably used AI at some point before that date too, though I honestly can't remember to what extent :p

---

## Current state

The engine currently runs a small 3D rendering demo inside a dockable editor, featuring two textured horse models with different material properties.

It has come quite a long way from rendering a triangle and then a spinning coloured square.

The rendering backend is currently implemented using Vulkan, with abstraction layers in place to accommodate other graphics APIs in the future.

### Core

- C++20 engine architecture.
- SDL3 windowing and event handling.
- Keyboard and mouse input.
- Custom event dispatcher.
- Logging and assertion systems.
- GLM-backed mathematics library.
- Perspective camera and free camera controller.

### Rendering

- Vulkan graphics backend.
- Physical and logical device management.
- Swapchain creation and recreation.
- Graphics pipelines and render passes.
- Runtime GLSL to SPIR-V compilation through shaderc.
- Vertex, index and uniform buffers.
- Staging buffers and GPU memory management.
- Descriptor sets and push constants.
- Multiple frames in flight and frame synchronization.
- Depth testing and multisample anti-aliasing (MSAA).
- Texture sampling, mipmap generation and anisotropic filtering.
- Meshes and materials.
- Directional lighting, specular lighting and normal mapping.
- Offscreen rendering to textures.

### Editor

- Dear ImGui integration.
- Dockable panels and detachable native windows.
- Resizable scene viewport.
- Viewport-specific camera controls.
- Hierarchy and Inspector panels (currently placeholders).
- Console panel with coloured log messages, severity filtering, text filtering, message selection and clipboard support.

### Asset loading

- OBJ mesh loading through tinyobjloader.
- Image loading through stb_image.
- Tangent generation through MikkTSpace.

Development is primarily done on Windows, with Linux builds and rendering also tested throughout development.

---

## Controls

| Input | Action |
|---|---|
| Hold Right Mouse Button | Enable camera movement and mouse look |
| Mouse Movement | Rotate camera |
| W / A / S / D | Move camera |
| Q / E | Move down / up |
| Escape | Release camera capture |
| Left Mouse Button | Interact with editor panels |
| Ctrl + Click | Toggle individual console message selection |
| Shift + Click | Select a range of console messages |
| Ctrl + C | Copy selected console messages |

Camera controls are active when capturing the mouse inside the scene viewport.

---

## Where I want to take it

My long-term goal is to build a general-purpose game engine with its own editor, rendering architecture, scene management, and gameplay systems.

I'm particularly interested in engine architecture, memory management, performance optimization, and understanding how professional game engines approach these problems.

The next major milestone is designing and implementing my own hybrid Entity Component System (ECS) and scene graph.

Some things I want to work on eventually include:

### Engine architecture

- Custom hybrid ECS.
- Archetype-based and sparse-set component storage.
- Scene graph and hierarchical transformations.
- Scene management and serialization.
- Custom memory allocators.
- Multithreading and a job system.
- Profiling and benchmarking.

### Editor

- Functional scene hierarchy.
- Component inspection and editing.
- Transform gizmos.
- Entity selection and viewport picking.
- Content browser.
- Undo and redo functionality.
- Editor and runtime separation.

### Rendering

- Frustum culling.
- Instanced rendering and batching.
- Shadow mapping.
- Physically based rendering (PBR).
- Post-processing.
- Dedicated 2D rendering.
- Additional graphics API support.

### Assets and gameplay

- Asset management and a virtual filesystem.
- Additional model formats, including glTF and potentially FBX.
- Scripting.
- Physics.
- Animation.
- Audio.

There's still a LOT to do, and realistically, this will probably take me quite a while.

These are things I'd like to explore and implement over time. How much of it actually gets done will depend on how much free time I have, what I learn along the way, and how many times I decide to refactor everything again.

---

## Building

Active development takes place on the `dev` branch. The `main` branch contains completed development milestones.

### Requirements

- A C++20 compiler and standard library with `std::format` support.
- CMake 3.20 or newer.
- A compatible build system.
- Vulkan SDK, including shaderc.
- A Vulkan-compatible graphics driver.
- Git with submodule support.
- SDL3 platform development dependencies when building on Linux.

### Cloning

To clone the main branch:

```sh
git clone --recurse-submodules https://github.com/jeryllah0815/JGameEngine.git
cd JGameEngine
```

To clone the development branch:

```sh
git clone --branch dev --recurse-submodules https://github.com/jeryllah0815/JGameEngine.git
cd JGameEngine
```

For an existing checkout:

```sh
git submodule update --init --recursive
```

### Configuring and compiling

```sh
cmake -S . -B build -DCMAKE_BUILD_TYPE=Debug
cmake --build build --config Debug --parallel
```

### Running

The executable is generated in `build/bin`.

Run the editor from that directory so it can locate its assets.

**Windows**

```powershell
cd build/bin
.\JGameEditor.exe
```

**Linux**

```sh
cd build/bin
./JGameEditor
```

The required runtime libraries must be available alongside the executable or through the appropriate system library paths.

Debug builds also require Vulkan validation layers.

CMake automatically copies the editor assets into the executable's output directory during the build.

---

## Dependencies

The following third-party libraries are included as Git submodules.

| Library | Purpose |
|---|---|
| [SDL3](https://github.com/libsdl-org/SDL) | Windowing, platform integration and input |
| [volk](https://github.com/zeux/volk) | Vulkan function loading |
| [GLM](https://github.com/g-truc/glm) | Mathematics |
| [spdlog](https://github.com/gabime/spdlog) | Logging |
| [stb](https://github.com/nothings/stb) | Image loading |
| [tinyobjloader](https://github.com/tinyobjloader/tinyobjloader) | OBJ model loading |
| [MikkTSpace](https://github.com/mmikk/MikkTSpace) | Tangent space generation |
| [Dear ImGui](https://github.com/ocornut/imgui) | Editor UI and docking |

Additional dependencies include:

- [Vulkan SDK](https://vulkan.lunarg.com/)
- [shaderc](https://github.com/google/shaderc)

All third-party libraries remain subject to their respective licenses.

---

## Project layout

```text
JGameEngine/
├── core/
│   ├── assets/
│   │   ├── models/
│   │   ├── shaders/
│   │   └── textures/
│   ├── external/
│   ├── src/
│   │   ├── Core/
│   │   │   └── UI/
│   │   ├── Debug/
│   │   ├── Events/
│   │   ├── Graphics/
│   │   │   └── Vulkan/
│   │   └── Math/
│   └── CMakeLists.txt
├── editor/
│   ├── src/
│   │   └── Panels/
│   └── CMakeLists.txt
├── doc/
│   ├── Obsidian/
│   └── tools/
├── tools/
│   ├── format.bat
│   └── format.sh
├── .clang-format
├── .editorconfig
├── .gitmodules
├── CMakeLists.txt
├── DEVLOG.md
└── README.md
```

| Directory | Description |
|---|---|
| `core/` | Engine library |
| `core/assets/` | Models, shaders and textures |
| `core/external/` | Third-party dependencies |
| `core/src/Core/` | Application lifecycle, windowing, input and UI integration |
| `core/src/Debug/` | Logging and assertions |
| `core/src/Events/` | Event definitions and dispatching |
| `core/src/Graphics/` | Rendering interfaces, graphics resources and camera systems |
| `core/src/Graphics/Vulkan/` | Vulkan backend implementation |
| `core/src/Math/` | Mathematical types and functions |
| `editor/` | Editor application and panels |
| `doc/` | Architecture and implementation documentation |
| `tools/` | Development utilities and formatting scripts |

---

## Documentation

I've started maintaining documentation using [Obsidian](https://obsidian.md/) to help keep track of the engine's architecture, class relationships, dependencies and rendering workflows.

This is also partially so that future me can remember what past me was trying to do.

The documentation includes:

- Engine architecture.
- Class relationship diagrams.
- Resource ownership and lifetime.
- Application lifecycle.
- Vulkan rendering flow.
- GPU synchronization.
- Asset loading and processing.
- Editor architecture.
- Development roadmap.

### Getting started

- [Documentation overview](doc/README.md)
- [Architecture overview](doc/Obsidian/Architecture/Architecture%20Overview.md)
- [Diagram exports](doc/Obsidian/Diagram%20Exports.md)
- [Coding conventions](doc/CODING_STYLE.md)

For the full experience, open `doc/Obsidian` as a vault in Obsidian. This enables graph view, backlinks, interactive Canvas diagrams and navigation between related notes.

---

## Code formatting

The project uses clang-format with a custom configuration based on the Microsoft C++ style.

Formatting scripts are provided for both Windows and Linux.

**Windows**

```powershell
.\tools\format.bat
```

**Linux / Git Bash**

```sh
bash tools/format.sh
```

The scripts format first-party C++ source files within `core/src` and `editor/src`, excluding third-party dependencies.

---

## References and learning resources

A significant portion of my early Vulkan implementation was developed while following the [Vulkan Tutorial](https://vulkan-tutorial.com/), alongside the official Vulkan documentation.

Some resources I've been using throughout development:

- [Vulkan Tutorial](https://vulkan-tutorial.com/)
- [Vulkan Documentation](https://docs.vulkan.org/)
- [Vulkan Specification](https://registry.khronos.org/vulkan/)
- [LearnOpenGL](https://learnopengl.com/)
- [SDL3 Documentation](https://wiki.libsdl.org/SDL3/FrontPage)
- [Dear ImGui](https://github.com/ocornut/imgui)
- [Game Programming Patterns](https://gameprogrammingpatterns.com/)

The Vulkan Tutorial's example listings are published under CC0, while its written content uses CC BY-SA 4.0. See the [tutorial's license information](https://github.com/Overv/VulkanTutorial#license).

---

## Contributing

This is primarily a personal learning and passion project.

Suggestions, feedback and discussions are welcome, especially if there's something I could be doing better or a different approach worth exploring.

I'd still like to implement most of the engine myself, as learning and understanding the underlying systems is a large part of why I'm doing this project.

---

## License

No project-wide license has been added for my original code yet.

Public availability does not grant a general license to reuse, modify or redistribute my original code. Third-party libraries, assets and other externally sourced materials remain subject to their respective licenses and notices.

---

## Final note

I'm building this because I enjoy learning how game engines work and challenging myself to build one.

There's no guarantee that this will ever become a fully featured game engine, but hopefully, by the end of it, I'll have a much better understanding of what goes into making one.

And hopefully, I'll actually make a game with it someday.