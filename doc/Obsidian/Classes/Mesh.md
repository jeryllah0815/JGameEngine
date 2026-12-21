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

# Mesh

The backend-neutral mesh interface exposes `GetIndexCount` and a virtual destructor. [[GraphicsContext]] creates it from [[MeshData]]. [[DrawCommand]] borrows it through `Geometry`. The backend binds [[VulkanMesh]] during scene recording.

## Source

- [core/src/Graphics/Mesh.h](https://github.com/jeryllah0815/JGameEngine/blob/e027579d0c0cb4d3f9aeb7715ead6ed54f089f8b/core/src/Graphics/Mesh.h)
