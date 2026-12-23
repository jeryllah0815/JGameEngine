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

# Texture2D

The common interface exposes width and height. `TextureColorSpace` distinguishes sRGB color from linear data. [[ImageLoader]] provides bytes and [[GraphicsContext]] chooses a concrete [[VulkanTexture2D]].

Material textures and the sampled scene color share this interface. [[ViewportPanel]] borrows the latter from the current target. See [[Texture Upload]] and [[Offscreen Rendering]].

## Source

- [core/src/Graphics/Texture2D.h](https://github.com/jeryllah0815/JGameEngine/blob/65919caa53016e43f2d040fc09d3c833cd3f4b57/core/src/Graphics/Texture2D.h)
