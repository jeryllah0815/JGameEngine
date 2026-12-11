---
type: class
status: implemented
subsystem: core
source_commit: e66743dfb552497bbb4e1f706721a7772c691171
tags:
  - class
  - core
---

# Application

`Core::Application` coordinates the SDL runtime, event processing, and rendering. The editor entry point constructs one application, calls `Init()` and `Run()`, then deletes it. The executable currently runs a rendering demo; a dockable editor UI is planned.

## Ownership and public interface

- `Application(name, args)` initializes [[Logger]] and rejects a second live application through `s_Instance`.
- `Init()` selects Vulkan through [[Renderer]], initializes SDL video, creates [[EventDispatcher]] and [[Window]], then creates and initializes [[GraphicsContext]].
- `Run()` processes SDL events and calls `DrawFrame()`, which invokes `GraphicsContext::SwapBuffers()`.
- Owns the window, dispatcher, and graphics context through `Unique<T>` from [[Core Types]].

## Runtime behavior

[[Input]] is updated before key and mouse-button [[Events]] are dispatched. Focus loss resets pressed keys/buttons before notifying listeners. Pixel-size changes call `RequestResize()` directly on the graphics context. Mouse motion updates the stored position without emitting an engine event.

While minimized, the loop waits up to 100 ms for one SDL event, processes it, drains the remaining queue, and skips drawing. A close event stops the loop before another draw.

## Lifetime constraints

The normal `Run()` exit path destroys the graphics context before the window and then calls `SDL_Quit()`. The destructor itself only clears the application singleton; the SDL cleanup described here belongs to the completed run path. `Init()`/`Run()` are expected to be used in that order.

See [[Application Lifecycle]] for the sequence and [[Core Runtime]] for the system boundary.

## Source

- `core/src/Core/Application.h` — [source](https://github.com/jeryllah0815/JGameEngine/blob/e66743dfb552497bbb4e1f706721a7772c691171/core/src/Core/Application.h)
- `core/src/Core/Application.cpp` — [source](https://github.com/jeryllah0815/JGameEngine/blob/e66743dfb552497bbb4e1f706721a7772c691171/core/src/Core/Application.cpp)
- `editor/src/Editor.cpp` — [source](https://github.com/jeryllah0815/JGameEngine/blob/e66743dfb552497bbb4e1f706721a7772c691171/editor/src/Editor.cpp)
