---
type: class
status: implemented
subsystem: graphics
source_commit: d44530d69ce4ed846cde545cb7c73d968c7edb1f
tags:
  - jgameengine
  - graphics
  - class
---

# RendererAPI

The enum currently contains `None` and `Vulkan`. [[Renderer]] stores the choice. The [[GraphicsContext]] factory throws for an unsupported selection.

A new backend also needs compatible window creation, platform initialization and resources. See [[API Boundaries]] and [[ImGuiLayer]].

## Source

- [core/src/Graphics/RendererAPI.h](https://github.com/jeryllah0815/JGameEngine/blob/d44530d69ce4ed846cde545cb7c73d968c7edb1f/core/src/Graphics/RendererAPI.h)
