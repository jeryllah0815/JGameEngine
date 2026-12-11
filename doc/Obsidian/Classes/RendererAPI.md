---
type: data
status: implemented
subsystem: rendering
source_commit: e66743dfb552497bbb4e1f706721a7772c691171
tags:
  - jgameengine
  - rendering
  - data
---

# RendererAPI

`Core::RendererAPI` is an enum containing `None = 0` and `Vulkan = 1`. [[Renderer]] stores it; [[Application]] currently selects Vulkan explicitly.

[[GraphicsContext]], [[Shader]], and [[Window]] branch on this selection. There is no Direct3D or OpenGL backend implemented in this snapshot.

Backend availability, selecting an API, and changing an already initialized renderer are separate concerns. The current enum implements selection only. [[API Boundaries]] describes the existing coupling and the future renderer interface.

## Source

- [`core/src/Graphics/RendererAPI.h`](https://github.com/jeryllah0815/JGameEngine/blob/e66743dfb552497bbb4e1f706721a7772c691171/core/src/Graphics/RendererAPI.h)
