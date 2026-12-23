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

# Mesh

The backend-neutral mesh interface exposes `GetIndexCount` and a virtual destructor. [[GraphicsContext]] creates it from [[MeshData]]. [[DrawCommand]] borrows it through `Geometry`. The backend binds [[VulkanMesh]] during scene recording.

## Source

- [core/src/Graphics/Mesh.h](https://github.com/jeryllah0815/JGameEngine/blob/d44530d69ce4ed846cde545cb7c73d968c7edb1f/core/src/Graphics/Mesh.h)
