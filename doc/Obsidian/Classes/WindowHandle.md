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

# WindowHandle

A value identifying an SDL window by ID. Each operation resolves the current pointer using `SDL_GetWindowFromID`. A zero or stale ID fails the validity and focus queries. Setting relative mode returns early for an invalid window or an unchanged setting.

[[ImGuiLayer]] translates an ImGui viewport into this handle. [[ViewportPanel]] supplies it to [[FreeCameraController]], so capture follows the panel when it leaves the main [[Window]].

## Source

- [core/src/Core/WindowHandle.h](https://github.com/jeryllah0815/JGameEngine/blob/e027579d0c0cb4d3f9aeb7715ead6ed54f089f8b/core/src/Core/WindowHandle.h)
- [core/src/Core/WindowHandle.cpp](https://github.com/jeryllah0815/JGameEngine/blob/e027579d0c0cb4d3f9aeb7715ead6ed54f089f8b/core/src/Core/WindowHandle.cpp)
