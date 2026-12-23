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

# ImageLoader

`LoadRGBA8` uses stb_image to return owned `ImageData` containing width, height and contiguous RGBA bytes. The expected size is four bytes per pixel. The same loader serves color and normal images.

The caller selects the color space when creating a [[Texture2D]]. See [[DemoScene]] and [[Texture Upload]].

## Source

- [core/src/Graphics/ImageLoader.h](https://github.com/jeryllah0815/JGameEngine/blob/d44530d69ce4ed846cde545cb7c73d968c7edb1f/core/src/Graphics/ImageLoader.h)
- [core/src/Graphics/ImageLoader.cpp](https://github.com/jeryllah0815/JGameEngine/blob/d44530d69ce4ed846cde545cb7c73d968c7edb1f/core/src/Graphics/ImageLoader.cpp)
