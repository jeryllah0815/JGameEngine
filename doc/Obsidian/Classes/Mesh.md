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

# Mesh

The backend-neutral mesh interface exposes `GetIndexCount` and a virtual destructor. [[GraphicsContext]] creates it from [[MeshData]]. [[DrawCommand]] borrows it through `Geometry`. The backend binds [[VulkanMesh]] during scene recording.

## Source

- [core/src/Graphics/Mesh.h](https://github.com/jeryllah0815/JGameEngine/blob/65919caa53016e43f2d040fc09d3c833cd3f4b57/core/src/Graphics/Mesh.h)
