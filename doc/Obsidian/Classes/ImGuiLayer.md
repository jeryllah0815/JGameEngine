---
type: class
status: implemented
subsystem: editor
source_commit: d44530d69ce4ed846cde545cb7c73d968c7edb1f
tags:
  - jgameengine
  - editor
  - class
  - windowing
  - sdl
---

# ImGuiLayer

Owns the Dear ImGui context and SDL3 platform backend. Construction enables keyboard navigation, docking and platform viewports. `ProcessEvent` forwards SDL events except for matching move notifications from secondary viewports during a left drag. `NewFrame` starts the SDL and ImGui frames. `EndFrame` calls `ImGui::Render` to finalize draw data.

## Detached panel behavior

```cpp
io.ConfigDockingTransparentPayload = true;
io.ConfigViewportsNoDefaultParent = false;
```

The constructor sets both options after enabling docking and viewports. The first keeps the drop targets on the destination. The second allows ImGui to assign the main viewport as the default owner of secondary windows. See [[Detached Windows]] for the event filter, focus rules and platform differences.

`HasVisibleWindows` examines all platform windows, their flags and drawable pixel sizes. [[Core Runtime]] uses the result to choose between ticking and waiting for events. `GetWindowHandle` resolves a [[WindowHandle]] for [[ViewportPanel]]. `RestartPlatformBackend` requires the renderer to be shut down first.

[[UIRenderer]] handles the GPU side. See [[Editor and Docking]] and [[Swapchain Recreation]].

## Source

- [core/src/Core/UI/ImGuiLayer.h](https://github.com/jeryllah0815/JGameEngine/blob/d44530d69ce4ed846cde545cb7c73d968c7edb1f/core/src/Core/UI/ImGuiLayer.h)
- [core/src/Core/UI/ImGuiLayer.cpp](https://github.com/jeryllah0815/JGameEngine/blob/d44530d69ce4ed846cde545cb7c73d968c7edb1f/core/src/Core/UI/ImGuiLayer.cpp)
