---
type: diagram
status: implemented
subsystem: architecture
source_commit: e66743dfb552497bbb4e1f706721a7772c691171
tags:
  - jgameengine
  - architecture
  - diagram
---

# Architecture Overview

The executable currently launches a rendering demo. [[Application]] handles the loop and events, [[Window]] owns the SDL window, and [[GraphicsContext]] selects [[VulkanContext]] through [[Renderer]] and [[RendererAPI]].

```mermaid
flowchart TD
  Editor["JGameEditor: main()"] --> App[Application]
  App --> Win["Window / SDL3"]
  App --> Events["EventDispatcher and Input"]
  App --> Context[GraphicsContext]
  Context --> Vulkan[VulkanContext]
  Vulkan --> Device[VulkanDevice]
  Vulkan --> Present["VulkanSwapChain and VulkanFramebuffer"]
  Vulkan --> Pipeline["VulkanPipeline and VulkanShader"]
  Vulkan --> Frames["Two VulkanFrameResource slots"]
  Vulkan --> Geometry["Shared VulkanBuffer geometry"]
```

The arrows above show creation/use, not C++ inheritance. [[Class Relationships]] gives the precise distinctions.

## Responsibility boundaries

- [[Core Runtime]]: lifecycle, logging, SDL event polling, and input state.
- [[Event System]]: engine event objects and subscriber dispatch.
- [[Rendering System]]: API selection, the context interface, and Vulkan rendering.
- [[Math and Coordinates]]: GLM aliases and explicit right-handed matrix helpers.

[[VulkanContext]] remains the bootstrap and frame coordinator. It also contains demo geometry, camera inputs, and animation; [[API Boundaries]] explains these transitional responsibilities. GPU resources are split into smaller classes rather than stored as one set of raw handles in the context.

See [[Resource Ownership]] for lifetime rules, [[Application Lifecycle]] for startup, and [[Rendering Roadmap]] for future separation. The existing [[Framebuffer]] interface is minimal; it is not an implemented offscreen render-target system.

## Source

- [`editor/src/Editor.cpp`](https://github.com/jeryllah0815/JGameEngine/blob/e66743dfb552497bbb4e1f706721a7772c691171/editor/src/Editor.cpp)
- [`core/src/Core/Application.cpp`](https://github.com/jeryllah0815/JGameEngine/blob/e66743dfb552497bbb4e1f706721a7772c691171/core/src/Core/Application.cpp)
- [`core/src/Graphics/Vulkan/VulkanContext.h`](https://github.com/jeryllah0815/JGameEngine/blob/e66743dfb552497bbb4e1f706721a7772c691171/core/src/Graphics/Vulkan/VulkanContext.h)
