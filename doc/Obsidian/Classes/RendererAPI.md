---
type: class
status: implemented
subsystem: graphics
source_commit: e027579d0c0cb4d3f9aeb7715ead6ed54f089f8b
tags:
  - jgameengine
  - graphics
  - class
---

# RendererAPI

The enum currently contains `None` and `Vulkan`. [[Renderer]] stores the choice. The [[GraphicsContext]] factory throws for an unsupported selection.

A new backend also needs compatible window creation, platform initialization and resources. See [[API Boundaries]] and [[ImGuiLayer]].

## Source

- [core/src/Graphics/RendererAPI.h](https://github.com/jeryllah0815/JGameEngine/blob/e027579d0c0cb4d3f9aeb7715ead6ed54f089f8b/core/src/Graphics/RendererAPI.h)
