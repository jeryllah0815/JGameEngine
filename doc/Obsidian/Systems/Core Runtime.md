---
type: system
status: implemented
subsystem: runtime
source_commit: e027579d0c0cb4d3f9aeb7715ead6ed54f089f8b
tags:
  - jgameengine
  - runtime
  - system
---

# Core Runtime

[[Application]] owns a [[Window]], [[EventDispatcher]], [[GraphicsContext]], [[ImGuiLayer]], [[PerspectiveCamera]] and [[FreeCameraController]]. The derived editor manages panels and content. [[Core Types]] defines the pointer aliases used for these relationships.

```mermaid
flowchart TD
    Frame[Input BeginFrame] --> Visible{Any visible platform window?}
    Visible -->|No| Wait[Wait for SDL event up to 100 ms]
    Visible -->|Yes| Poll[Drain queued events]
    Wait --> Poll
    Poll --> Time[Clamp delta to 0 through 0.1 seconds]
    Time --> Close{Still running?}
    Close -->|No| Stop[Shutdown]
    Close -->|Yes| Ready{Visible now?}
    Ready -->|No| Frame
    Ready -->|Yes| UI[BuildUI]
    UI --> Update[Controller then editor update]
    Update --> Render[DrawFrame]
    Render --> Frame
```

A detached window can keep the loop active after the main window is minimized. When all are hidden the timeout avoids continuous polling. [[Logger]] starts before initialization checks. [[Assertions]] are fatal. See [[Application Lifecycle]], [[Event System]] and [[Milestone Checks]].

## Source

- [core/src/Core/Application.h](https://github.com/jeryllah0815/JGameEngine/blob/e027579d0c0cb4d3f9aeb7715ead6ed54f089f8b/core/src/Core/Application.h)
- [core/src/Core/Application.cpp](https://github.com/jeryllah0815/JGameEngine/blob/e027579d0c0cb4d3f9aeb7715ead6ed54f089f8b/core/src/Core/Application.cpp)
- [core/src/Core/UI/ImGuiLayer.h](https://github.com/jeryllah0815/JGameEngine/blob/e027579d0c0cb4d3f9aeb7715ead6ed54f089f8b/core/src/Core/UI/ImGuiLayer.h)
- [core/src/Core/UI/ImGuiLayer.cpp](https://github.com/jeryllah0815/JGameEngine/blob/e027579d0c0cb4d3f9aeb7715ead6ed54f089f8b/core/src/Core/UI/ImGuiLayer.cpp)
- [editor/src/Editor.cpp](https://github.com/jeryllah0815/JGameEngine/blob/e027579d0c0cb4d3f9aeb7715ead6ed54f089f8b/editor/src/Editor.cpp)
