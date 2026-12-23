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

# MeshData

CPU geometry consists of `Vertices`, a vector of [[Vertex]], and `Indices`, a vector of unsigned 32-bit indices. [[MeshLoader]] produces it, [[MeshProcessing]] may rewrite both vectors and [[VulkanMesh]] uploads the result.

The GPU [[Mesh]] has a separate lifetime. [[DemoScene]] can discard local CPU geometry after the synchronous transfer completes.

## Source

- [core/src/Graphics/MeshData.h](https://github.com/jeryllah0815/JGameEngine/blob/65919caa53016e43f2d040fc09d3c833cd3f4b57/core/src/Graphics/MeshData.h)
