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

# GraphicsContext

The abstract boundary between [[Application]], [[DemoScene]] and the graphics backend. `Create` consults [[Renderer]] and returns an owned [[VulkanContext]] for Vulkan.

| Group | Calls |
| --- | --- |
| Lifetime | `Init` with a borrowed window, `WaitIdle`, `Shutdown` |
| Content | `CreateMesh`, `CreateTexture2D`, `CreateMaterial` |
| Frame | `PrepareFrame`, `RenderFrame` with [[DrawCommand]] span and [[RenderFrameData]] |
| Size | `RequestResize` for presentation, `RequestSceneResize` for the scene |
| UI | `InitUI`, `ShutdownUI`, `NeedsUIRebuild`, `GetUIRenderer`, `GetSceneColorTexture` |

The returned scene texture is borrowed. Acquire it again each frame because the slot rotates and resize replaces targets. See [[API Boundaries]].

## Source

- [core/src/Graphics/GraphicsContext.h](https://github.com/jeryllah0815/JGameEngine/blob/e027579d0c0cb4d3f9aeb7715ead6ed54f089f8b/core/src/Graphics/GraphicsContext.h)
- [core/src/Graphics/GraphicsContext.cpp](https://github.com/jeryllah0815/JGameEngine/blob/e027579d0c0cb4d3f9aeb7715ead6ed54f089f8b/core/src/Graphics/GraphicsContext.cpp)
