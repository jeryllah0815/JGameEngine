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

# UIRenderer

`NewFrame` advances the GPU backend. `RegisterTexture` returns an ImGui texture ID for a borrowed [[Texture2D]]. `UnregisterTexture` removes the registration before its underlying view disappears.

[[VulkanImGuiRenderer]] implements this interface. [[ViewportPanel]] uses it without handling descriptor sets. [[ImGuiLayer]] separately owns platform events and frame construction.

## Source

- [core/src/Core/UI/UIRenderer.h](https://github.com/jeryllah0815/JGameEngine/blob/e027579d0c0cb4d3f9aeb7715ead6ed54f089f8b/core/src/Core/UI/UIRenderer.h)
