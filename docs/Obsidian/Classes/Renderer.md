---
type: class
status: implemented
subsystem: rendering
source_commit: e66743dfb552497bbb4e1f706721a7772c691171
tags:
  - jgameengine
  - rendering
  - class
---

# Renderer

`Core::Renderer` is currently a static holder for [[RendererAPI]]. `GetAPI()` reads `s_API`, and `SetAPI(RendererAPI)` writes it. The initial value is `None`; [[Application]] sets it to `Vulkan` during initialization.

[[GraphicsContext]] and [[Shader]] factories use this selection, and [[Window]] uses it to choose SDL window flags.

There are no render commands, draw queue, scene traversal, resource registry, or device owned by this class. Setting the enum after resources exist does not migrate them to another backend. The intended higher-level submission boundary is future work in [[API Boundaries]] and [[Rendering Roadmap]].

## Source

- [`core/src/Graphics/Renderer.h`](https://github.com/jeryllah0815/JGameEngine/blob/e66743dfb552497bbb4e1f706721a7772c691171/core/src/Graphics/Renderer.h)
- [`core/src/Graphics/Renderer.cpp`](https://github.com/jeryllah0815/JGameEngine/blob/e66743dfb552497bbb4e1f706721a7772c691171/core/src/Graphics/Renderer.cpp)
