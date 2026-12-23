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

# MeshLoader

`MeshLoader::LoadOBJ` uses tinyobjloader to read the OBJ. Vertices are keyed by position, texture coordinate and normal indices. A position shared across two UV seams therefore can produce two vertices. The importer flips V and requires valid normals.

Export normals and usable UVs when authoring a normal-mapped asset. Pass [[MeshData]] through [[MeshProcessing]] before [[GraphicsContext]] creates a GPU mesh. See [[Asset Pipeline]].

## Source

- [core/src/Graphics/MeshLoader.h](https://github.com/jeryllah0815/JGameEngine/blob/d44530d69ce4ed846cde545cb7c73d968c7edb1f/core/src/Graphics/MeshLoader.h)
- [core/src/Graphics/MeshLoader.cpp](https://github.com/jeryllah0815/JGameEngine/blob/d44530d69ce4ed846cde545cb7c73d968c7edb1f/core/src/Graphics/MeshLoader.cpp)
