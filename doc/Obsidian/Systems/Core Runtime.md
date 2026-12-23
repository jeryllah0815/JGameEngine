---
type: system
status: implemented
subsystem: runtime
source_commit: 65919caa53016e43f2d040fc09d3c833cd3f4b57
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
    Visible -->|Yes| Begin[Begin CPU capture]
    Wait --> Begin
    Begin --> Poll[Drain queued events]
    Poll --> Time[Clamp delta to 0 through 0.1 seconds]
    Time --> Close{Still running?}
    Close -->|No| Stop[Cancel capture and shut down]
    Close -->|Yes| Ready{Visible now?}
    Ready -->|No| Cancel[Cancel capture]
    Cancel --> Frame
    Ready -->|Yes| UI[BuildUI]
    UI --> Update[Controller then editor update]
    Update --> Render[DrawFrame]
    Render --> EndCPU[End CPU frame]
    EndCPU --> Frame
```

A detached window can keep the loop active after the main window is minimized. When all are hidden the timeout avoids continuous polling. [[Logger]] starts before initialization checks. [[Assertions]] are fatal. See [[Application Lifecycle]], [[Event System]] and [[Milestone Checks]].

The optional hidden-window wait occurs before [[ProfileRecorder]] starts. The simulation delta is clamped independently. See [[CPU Profiling]] to interpret the measured interval.

## Source

- [core/src/Core/Application.h](https://github.com/jeryllah0815/JGameEngine/blob/65919caa53016e43f2d040fc09d3c833cd3f4b57/core/src/Core/Application.h)
- [core/src/Core/Application.cpp](https://github.com/jeryllah0815/JGameEngine/blob/65919caa53016e43f2d040fc09d3c833cd3f4b57/core/src/Core/Application.cpp)
- [core/src/Core/UI/ImGuiLayer.h](https://github.com/jeryllah0815/JGameEngine/blob/65919caa53016e43f2d040fc09d3c833cd3f4b57/core/src/Core/UI/ImGuiLayer.h)
- [core/src/Core/UI/ImGuiLayer.cpp](https://github.com/jeryllah0815/JGameEngine/blob/65919caa53016e43f2d040fc09d3c833cd3f4b57/core/src/Core/UI/ImGuiLayer.cpp)
- [editor/src/Editor.cpp](https://github.com/jeryllah0815/JGameEngine/blob/65919caa53016e43f2d040fc09d3c833cd3f4b57/editor/src/Editor.cpp)
