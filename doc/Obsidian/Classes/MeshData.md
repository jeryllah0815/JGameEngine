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

# MeshData

CPU geometry consists of `Vertices`, a vector of [[Vertex]], and `Indices`, a vector of unsigned 32-bit indices. [[MeshLoader]] produces it, [[MeshProcessing]] may rewrite both vectors and [[VulkanMesh]] uploads the result.

The GPU [[Mesh]] has a separate lifetime. [[DemoScene]] can discard local CPU geometry after the synchronous transfer completes.

## Source

- [core/src/Graphics/MeshData.h](https://github.com/jeryllah0815/JGameEngine/blob/e027579d0c0cb4d3f9aeb7715ead6ed54f089f8b/core/src/Graphics/MeshData.h)
