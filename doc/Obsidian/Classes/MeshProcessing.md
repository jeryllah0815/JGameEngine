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

# MeshProcessing

`GenerateTangents` feeds triangle corners to MikkTSpace. It validates finite tangents and rebuilds [[MeshData]] using the original index and generated tangent as the key. Corners with incompatible tangent frames can split even when their original index matched.

The fourth [[Vertex]] tangent component carries handedness. Supply mesh normals and UVs from [[MeshLoader]]. See [[Asset Pipeline]].

## Source

- [core/src/Graphics/MeshProcessing.h](https://github.com/jeryllah0815/JGameEngine/blob/d44530d69ce4ed846cde545cb7c73d968c7edb1f/core/src/Graphics/MeshProcessing.h)
- [core/src/Graphics/MeshProcessing.cpp](https://github.com/jeryllah0815/JGameEngine/blob/d44530d69ce4ed846cde545cb7c73d968c7edb1f/core/src/Graphics/MeshProcessing.cpp)
