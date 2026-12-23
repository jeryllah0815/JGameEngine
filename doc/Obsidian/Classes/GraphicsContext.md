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

- [core/src/Graphics/GraphicsContext.h](https://github.com/jeryllah0815/JGameEngine/blob/65919caa53016e43f2d040fc09d3c833cd3f4b57/core/src/Graphics/GraphicsContext.h)
- [core/src/Graphics/GraphicsContext.cpp](https://github.com/jeryllah0815/JGameEngine/blob/65919caa53016e43f2d040fc09d3c833cd3f4b57/core/src/Graphics/GraphicsContext.cpp)
