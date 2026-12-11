---
type: class
status: implemented
subsystem: core
source_commit: e66743dfb552497bbb4e1f706721a7772c691171
tags:
  - class
  - core
  - platform
---

# Window

`Core::Window` owns one `SDL_Window*`. It creates a resizable window and adds `SDL_WINDOW_VULKAN` when [[RendererAPI]] selects Vulkan.

## Public interface

- `Window(WindowProps, EventDispatcher*)` creates the native window.
- `GetSDLWindow()` returns a borrowed native handle for SDL/Vulkan integration.
- `~Window()` destroys the native window.
- Copy construction, copy assignment, move construction, and move assignment are deleted.

`WindowProps` supplies title, width, and height. The window constructor passes these values to SDL immediately.

## Relationships and lifetime

[[Application]] owns the window and initializes SDL before constructing it. [[GraphicsContext]] borrows the window; [[VulkanContext]] uses its native handle to create a surface and query pixel dimensions. The graphics context is shut down before the window is destroyed.

The constructor accepts and stores a borrowed [[EventDispatcher]] pointer, but the current implementation does not use that member to poll or emit events. Event translation lives in [[Application]], as shown in [[Event System]].

Unsupported rendering APIs and window-creation failure currently log and terminate the process. This class has SDL-facing responsibilities rather than being a fully backend-independent window abstraction.

## Source

- `core/src/Core/Window.h` — [source](https://github.com/jeryllah0815/JGameEngine/blob/e66743dfb552497bbb4e1f706721a7772c691171/core/src/Core/Window.h)
- `core/src/Core/Window.cpp` — [source](https://github.com/jeryllah0815/JGameEngine/blob/e66743dfb552497bbb4e1f706721a7772c691171/core/src/Core/Window.cpp)
