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

# UIRenderer

`NewFrame` advances the GPU backend. `RegisterTexture` returns an ImGui texture ID for a borrowed [[Texture2D]]. `UnregisterTexture` removes the registration before its underlying view disappears.

[[VulkanImGuiRenderer]] implements this interface. [[ViewportPanel]] uses it without handling descriptor sets. [[ImGuiLayer]] separately owns platform events and frame construction.

## Source

- [core/src/Core/UI/UIRenderer.h](https://github.com/jeryllah0815/JGameEngine/blob/65919caa53016e43f2d040fc09d3c833cd3f4b57/core/src/Core/UI/UIRenderer.h)
