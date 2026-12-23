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

# GraphicsContext

The abstract boundary between [[Application]], [[DemoScene]] and the graphics backend. `Create` consults [[Renderer]] and returns an owned [[VulkanContext]] for Vulkan.

| Group | Calls |
| --- | --- |
| Lifetime | `Init` with a borrowed window, `WaitIdle`, `Shutdown` |
| Content | `CreateMesh`, `CreateTexture2D`, `CreateMaterial` |
| Frame | `PrepareFrame`, `RenderFrame` with [[DrawCommand]] span and [[RenderFrameData]] |
| Size | `RequestResize` for presentation, `RequestSceneResize` for the scene |
| UI | `InitUI`, `ShutdownUI`, `NeedsUIRebuild`, `GetUIRenderer`, `GetSceneColorTexture` |

Call `PrepareFrame` before building UI or borrowing the scene texture. Acquire that reference again each frame because the slot rotates and [[Scene Target Resize]] can replace its target. A panel request during UI construction can take effect on a later preparation. See [[API Boundaries]].

## Source

- [core/src/Graphics/GraphicsContext.h](https://github.com/jeryllah0815/JGameEngine/blob/d44530d69ce4ed846cde545cb7c73d968c7edb1f/core/src/Graphics/GraphicsContext.h)
- [core/src/Graphics/GraphicsContext.cpp](https://github.com/jeryllah0815/JGameEngine/blob/d44530d69ce4ed846cde545cb7c73d968c7edb1f/core/src/Graphics/GraphicsContext.cpp)
