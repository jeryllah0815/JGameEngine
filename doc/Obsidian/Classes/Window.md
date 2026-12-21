---
type: class
status: implemented
subsystem: runtime
source_commit: e027579d0c0cb4d3f9aeb7715ead6ed54f089f8b
tags:
  - jgameengine
  - runtime
  - class
---

# Window

`Window(const WindowProps&)` creates and owns the main resizable SDL window. [[Application]] passes the editor title and an initial size of 1280 × 720. [[RendererAPI]] determines whether SDL needs Vulkan surface support.

`GetSDLWindow` exposes the native pointer for platform calls. `GetHandle` returns a non-owning [[WindowHandle]]. Event translation belongs to [[Application]]. ImGui manages detached windows through [[ImGuiLayer]].

Keep the main window alive until [[VulkanContext]] has released its surface. See [[Resource Ownership]].

## Source

- [core/src/Core/Window.h](https://github.com/jeryllah0815/JGameEngine/blob/e027579d0c0cb4d3f9aeb7715ead6ed54f089f8b/core/src/Core/Window.h)
- [core/src/Core/Window.cpp](https://github.com/jeryllah0815/JGameEngine/blob/e027579d0c0cb4d3f9aeb7715ead6ed54f089f8b/core/src/Core/Window.cpp)
