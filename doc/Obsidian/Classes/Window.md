---
type: class
status: implemented
subsystem: runtime
source_commit: d44530d69ce4ed846cde545cb7c73d968c7edb1f
tags:
  - jgameengine
  - runtime
  - class
---

# Window

`Window(const WindowProps&)` creates and owns the main resizable SDL window. [[Application]] passes the editor title and an initial size of 1280 × 720. [[RendererAPI]] determines whether SDL needs Vulkan surface support.

`GetSDLWindow` exposes the native pointer for platform calls. `GetHandle` returns a non-owning [[WindowHandle]]. SDL delivers events through `SDL_AppEvent`. [[Application]] translates them and filters main-window close and pixel resize events by ID. See [[Event System]]. ImGui manages [[Detached Windows]] through [[ImGuiLayer]]. A panel can be a separate native window while the editor remains its owner.

Keep the main window alive until [[VulkanContext]] has released its surface. See [[Resource Ownership]].

## Source

- [core/src/Core/Window.h](https://github.com/jeryllah0815/JGameEngine/blob/d44530d69ce4ed846cde545cb7c73d968c7edb1f/core/src/Core/Window.h)
- [core/src/Core/Window.cpp](https://github.com/jeryllah0815/JGameEngine/blob/d44530d69ce4ed846cde545cb7c73d968c7edb1f/core/src/Core/Window.cpp)
