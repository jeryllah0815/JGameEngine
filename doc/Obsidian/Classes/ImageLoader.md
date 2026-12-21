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

# ImageLoader

`LoadRGBA8` uses stb_image to return owned `ImageData` containing width, height and contiguous RGBA bytes. The expected size is four bytes per pixel. The same loader serves color and normal images.

The caller selects the color space when creating a [[Texture2D]]. See [[DemoScene]] and [[Texture Upload]].

## Source

- [core/src/Graphics/ImageLoader.h](https://github.com/jeryllah0815/JGameEngine/blob/e027579d0c0cb4d3f9aeb7715ead6ed54f089f8b/core/src/Graphics/ImageLoader.h)
- [core/src/Graphics/ImageLoader.cpp](https://github.com/jeryllah0815/JGameEngine/blob/e027579d0c0cb4d3f9aeb7715ead6ed54f089f8b/core/src/Graphics/ImageLoader.cpp)
