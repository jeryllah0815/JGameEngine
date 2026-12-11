---
type: system
status: implemented
subsystem: core
source_commit: e66743dfb552497bbb4e1f706721a7772c691171
tags:
  - system
  - core
---

# Core Runtime

The runtime connects process startup, SDL window/input services, and the selected renderer. `editor/src/Editor.cpp` is currently a minimal entry point, not a dockable editor implementation.

```mermaid
flowchart TD
    Entry[Editor main] --> App[Application]
    App --> Log[Logger]
    App --> SDL[SDL video and event queue]
    App --> Window[Window]
    App --> Input[Input]
    App --> Dispatch[EventDispatcher]
    App --> Context[GraphicsContext]
    Context --> VK[VulkanContext]
```

## Main responsibilities

- [[Application]] owns [[Window]], [[EventDispatcher]], and [[GraphicsContext]]. It selects [[RendererAPI]] through [[Renderer]].
- [[Window]] owns the native SDL window; the Vulkan context borrows it.
- [[Input]] stores the current key, mouse-button, and pointer snapshot.
- [[Event System]] translates and dispatches notifications synchronously.
- [[Logger]] and [[Assertions]] provide diagnostics.
- [[VulkanContext]] runs rendering through the generic context interface; see [[Rendering System]].

The drawing path is `Run()` → `DrawFrame()` → `GraphicsContext::SwapBuffers()`. Application updates currently have no layer stack, ECS, script runtime, camera object, or fixed simulation timestep. The demo's animation and camera matrices are still assembled inside the Vulkan context.

See [[Application Lifecycle]] for startup/shutdown ordering, [[API Boundaries]] for current coupling, and [[Rendering Roadmap]] for future separation.

## Source

- `editor/src/Editor.cpp` — [source](https://github.com/jeryllah0815/JGameEngine/blob/e66743dfb552497bbb4e1f706721a7772c691171/editor/src/Editor.cpp)
- `core/src/Core/Application.cpp` — [source](https://github.com/jeryllah0815/JGameEngine/blob/e66743dfb552497bbb4e1f706721a7772c691171/core/src/Core/Application.cpp)
- `core/src/Core/Application.h` — [source](https://github.com/jeryllah0815/JGameEngine/blob/e66743dfb552497bbb4e1f706721a7772c691171/core/src/Core/Application.h)
