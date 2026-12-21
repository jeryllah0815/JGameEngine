---
type: concept
status: implemented
subsystem: graphics
source_commit: e027579d0c0cb4d3f9aeb7715ead6ed54f089f8b
tags:
  - jgameengine
  - graphics
  - concept
---

# Texture Upload

[[ImageLoader]] decodes an RGBA8 image. [[VulkanTexture2D]] computes `bit_width(max(width, height))` levels, checks the byte count and uploads via a coherent [[VulkanBuffer]]. The local upload helper uses [[Vulkan Utility]] to submit the work.

```mermaid
flowchart TD
    CPU[RGBA8 staging bytes] --> T[All levels to transfer destination]
    T --> Copy[Copy into level zero]
    Copy --> More{Another level?}
    More -->|Yes| Src[Previous level to transfer source]
    Src --> Blit[Linear blit to next smaller level]
    Blit --> Read[Previous level to shader read]
    Read --> More
    More -->|No| Last[Last level to shader read]
    Last --> Sample[Sample through view and sampler]
```

For an 8 × 4 source the chain is 8 × 4, 4 × 2, 2 × 1, 1 × 1. The final transition also handles a one-level texture. [[VulkanImage]] explicitly records barriers. A sampled render target instead receives its contents from [[Offscreen Rendering]].

Use linear sampling data for the normal map and sRGB decoding for base color. See [[Asset Pipeline]] and [[Staging Uploads]].

## Source

- [core/src/Graphics/Vulkan/VulkanImage.h](https://github.com/jeryllah0815/JGameEngine/blob/e027579d0c0cb4d3f9aeb7715ead6ed54f089f8b/core/src/Graphics/Vulkan/VulkanImage.h)
- [core/src/Graphics/Vulkan/VulkanImage.cpp](https://github.com/jeryllah0815/JGameEngine/blob/e027579d0c0cb4d3f9aeb7715ead6ed54f089f8b/core/src/Graphics/Vulkan/VulkanImage.cpp)
- [core/src/Graphics/Vulkan/VulkanTexture2D.h](https://github.com/jeryllah0815/JGameEngine/blob/e027579d0c0cb4d3f9aeb7715ead6ed54f089f8b/core/src/Graphics/Vulkan/VulkanTexture2D.h)
- [core/src/Graphics/Vulkan/VulkanTexture2D.cpp](https://github.com/jeryllah0815/JGameEngine/blob/e027579d0c0cb4d3f9aeb7715ead6ed54f089f8b/core/src/Graphics/Vulkan/VulkanTexture2D.cpp)
- [core/src/Graphics/Vulkan/VulkanUtility.h](https://github.com/jeryllah0815/JGameEngine/blob/e027579d0c0cb4d3f9aeb7715ead6ed54f089f8b/core/src/Graphics/Vulkan/VulkanUtility.h)
- [core/src/Graphics/Vulkan/VulkanUtility.cpp](https://github.com/jeryllah0815/JGameEngine/blob/e027579d0c0cb4d3f9aeb7715ead6ed54f089f8b/core/src/Graphics/Vulkan/VulkanUtility.cpp)
- [core/src/Graphics/ImageLoader.h](https://github.com/jeryllah0815/JGameEngine/blob/e027579d0c0cb4d3f9aeb7715ead6ed54f089f8b/core/src/Graphics/ImageLoader.h)
- [core/src/Graphics/ImageLoader.cpp](https://github.com/jeryllah0815/JGameEngine/blob/e027579d0c0cb4d3f9aeb7715ead6ed54f089f8b/core/src/Graphics/ImageLoader.cpp)
