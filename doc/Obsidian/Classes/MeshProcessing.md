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

# MeshProcessing

`GenerateTangents` feeds triangle corners to MikkTSpace. It validates finite tangents and rebuilds [[MeshData]] using the original index and generated tangent as the key. Corners with incompatible tangent frames can split even when their original index matched.

The fourth [[Vertex]] tangent component carries handedness. Supply mesh normals and UVs from [[MeshLoader]]. See [[Asset Pipeline]].

## Source

- [core/src/Graphics/MeshProcessing.h](https://github.com/jeryllah0815/JGameEngine/blob/65919caa53016e43f2d040fc09d3c833cd3f4b57/core/src/Graphics/MeshProcessing.h)
- [core/src/Graphics/MeshProcessing.cpp](https://github.com/jeryllah0815/JGameEngine/blob/65919caa53016e43f2d040fc09d3c833cd3f4b57/core/src/Graphics/MeshProcessing.cpp)
