---
type: class
status: implemented
subsystem: editor
source_commit: 65919caa53016e43f2d040fc09d3c833cd3f4b57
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

- [core/src/Core/UI/ImGuiLayer.h](https://github.com/jeryllah0815/JGameEngine/blob/65919caa53016e43f2d040fc09d3c833cd3f4b57/core/src/Core/UI/ImGuiLayer.h)
- [core/src/Core/UI/ImGuiLayer.cpp](https://github.com/jeryllah0815/JGameEngine/blob/65919caa53016e43f2d040fc09d3c833cd3f4b57/core/src/Core/UI/ImGuiLayer.cpp)
