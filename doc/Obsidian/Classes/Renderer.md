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

# Renderer

`Renderer::SetAPI` writes the static backend choice. `GetAPI` reads it. The initial value is `None`. [[Application]] selects Vulkan before creating [[Window]] and [[GraphicsContext]].

Frame execution belongs to the selected context. See [[RendererAPI]] and [[API Boundaries]].

## Source

- [core/src/Graphics/Renderer.h](https://github.com/jeryllah0815/JGameEngine/blob/e027579d0c0cb4d3f9aeb7715ead6ed54f089f8b/core/src/Graphics/Renderer.h)
- [core/src/Graphics/Renderer.cpp](https://github.com/jeryllah0815/JGameEngine/blob/e027579d0c0cb4d3f9aeb7715ead6ed54f089f8b/core/src/Graphics/Renderer.cpp)
