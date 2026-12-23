---
type: class
status: implemented
subsystem: graphics
source_commit: 65919caa53016e43f2d040fc09d3c833cd3f4b57
tags:
  - jgameengine
  - graphics
  - class
---

# Renderer

`Renderer::SetAPI` writes the static backend choice. `GetAPI` reads it. The initial value is `None`. [[Application]] selects Vulkan before creating [[Window]] and [[GraphicsContext]].

Frame execution belongs to the selected context. See [[RendererAPI]] and [[API Boundaries]].

## Source

- [core/src/Graphics/Renderer.h](https://github.com/jeryllah0815/JGameEngine/blob/65919caa53016e43f2d040fc09d3c833cd3f4b57/core/src/Graphics/Renderer.h)
- [core/src/Graphics/Renderer.cpp](https://github.com/jeryllah0815/JGameEngine/blob/65919caa53016e43f2d040fc09d3c833cd3f4b57/core/src/Graphics/Renderer.cpp)
