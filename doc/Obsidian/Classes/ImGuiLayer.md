---
type: class
status: implemented
subsystem: editor
source_commit: e027579d0c0cb4d3f9aeb7715ead6ed54f089f8b
tags:
  - jgameengine
  - editor
  - class
---

# ImGuiLayer

Owns the Dear ImGui context and SDL3 platform backend. Construction enables keyboard navigation, docking and platform viewports. `ProcessEvent` forwards SDL input. `NewFrame` starts the SDL and ImGui frames. `EndFrame` calls `ImGui::Render` to finalize draw data.

`HasVisibleWindows` examines all platform windows, their flags and drawable pixel sizes. `GetWindowHandle` resolves a [[WindowHandle]] for [[ViewportPanel]]. `RestartPlatformBackend` requires the renderer to be shut down first.

[[UIRenderer]] handles the GPU side. See [[Editor and Docking]] and [[Swapchain Recreation]].

## Source

- [core/src/Core/UI/ImGuiLayer.h](https://github.com/jeryllah0815/JGameEngine/blob/e027579d0c0cb4d3f9aeb7715ead6ed54f089f8b/core/src/Core/UI/ImGuiLayer.h)
- [core/src/Core/UI/ImGuiLayer.cpp](https://github.com/jeryllah0815/JGameEngine/blob/e027579d0c0cb4d3f9aeb7715ead6ed54f089f8b/core/src/Core/UI/ImGuiLayer.cpp)
