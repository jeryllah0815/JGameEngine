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

# MeshData

CPU geometry consists of `Vertices`, a vector of [[Vertex]], and `Indices`, a vector of unsigned 32-bit indices. [[MeshLoader]] produces it, [[MeshProcessing]] may rewrite both vectors and [[VulkanMesh]] uploads the result.

The GPU [[Mesh]] has a separate lifetime. [[DemoScene]] can discard local CPU geometry after the synchronous transfer completes.

## Source

- [core/src/Graphics/MeshData.h](https://github.com/jeryllah0815/JGameEngine/blob/d44530d69ce4ed846cde545cb7c73d968c7edb1f/core/src/Graphics/MeshData.h)
