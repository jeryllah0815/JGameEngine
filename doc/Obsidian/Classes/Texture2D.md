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

# Texture2D

The common interface exposes width and height. `TextureColorSpace` distinguishes sRGB color from linear data. [[ImageLoader]] provides bytes and [[GraphicsContext]] chooses a concrete [[VulkanTexture2D]].

Material textures and the sampled scene color share this interface. [[ViewportPanel]] borrows the latter from the current target. See [[Texture Upload]] and [[Offscreen Rendering]].

## Source

- [core/src/Graphics/Texture2D.h](https://github.com/jeryllah0815/JGameEngine/blob/d44530d69ce4ed846cde545cb7c73d968c7edb1f/core/src/Graphics/Texture2D.h)
