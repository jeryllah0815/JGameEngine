---
type: class
status: implemented
subsystem: editor
source_commit: d44530d69ce4ed846cde545cb7c73d968c7edb1f
tags:
  - jgameengine
  - editor
  - class
---

# UIRenderer

`NewFrame` advances the GPU backend. `RegisterTexture` returns an ImGui texture ID for a borrowed [[Texture2D]]. `UnregisterTexture` removes the registration before its underlying view disappears.

[[VulkanImGuiRenderer]] implements this interface. [[ViewportPanel]] uses it without handling descriptor sets. [[ImGuiLayer]] separately owns platform events and frame construction.

## Source

- [core/src/Core/UI/UIRenderer.h](https://github.com/jeryllah0815/JGameEngine/blob/d44530d69ce4ed846cde545cb7c73d968c7edb1f/core/src/Core/UI/UIRenderer.h)
