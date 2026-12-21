---
type: system
status: implemented
subsystem: graphics
source_commit: e027579d0c0cb4d3f9aeb7715ead6ed54f089f8b
tags:
  - jgameengine
  - graphics
  - system
---

# Rendering System

Start at [[EditorApplication]] for scene submission and [[GraphicsContext]] for backend creation. [[Renderer]] only stores the selected API.

## Three timelines

| Lifetime | Examples | Recreated when |
| --- | --- | --- |
| Scene | [[Mesh]], [[Material]], [[Texture2D]] | Editor replaces assets or shuts down |
| Frame slot | [[VulkanFrameResource]], [[VulkanRenderTarget]] | Slot resources initialize with the context. Targets change on panel resize |
| Presented image | [[VulkanSwapchain]] views, [[VulkanFramebuffer]] and render-finished semaphores | Main swapchain recreation |

[[RenderFrameData]] supplies the camera and directional light. Each [[DrawCommand]] supplies a transform and borrowed resources. [[VulkanPipeline]] draws the scene with depth and optional MSAA. [[VulkanSwapchainRenderPass]] receives the main ImGui draw data. [[VulkanImGuiRenderer]] handles texture registration and platform rendering integration.

Follow [[Vulkan Frame Flow]], [[Offscreen Rendering]], [[Asset Pipeline]] and [[API Boundaries]].

## Source

- [core/src/Graphics/GraphicsContext.h](https://github.com/jeryllah0815/JGameEngine/blob/e027579d0c0cb4d3f9aeb7715ead6ed54f089f8b/core/src/Graphics/GraphicsContext.h)
- [core/src/Graphics/GraphicsContext.cpp](https://github.com/jeryllah0815/JGameEngine/blob/e027579d0c0cb4d3f9aeb7715ead6ed54f089f8b/core/src/Graphics/GraphicsContext.cpp)
- [core/src/Graphics/RenderFrameData.h](https://github.com/jeryllah0815/JGameEngine/blob/e027579d0c0cb4d3f9aeb7715ead6ed54f089f8b/core/src/Graphics/RenderFrameData.h)
- [core/src/Graphics/DrawCommand.h](https://github.com/jeryllah0815/JGameEngine/blob/e027579d0c0cb4d3f9aeb7715ead6ed54f089f8b/core/src/Graphics/DrawCommand.h)
- [core/src/Graphics/Vulkan/VulkanContext.h](https://github.com/jeryllah0815/JGameEngine/blob/e027579d0c0cb4d3f9aeb7715ead6ed54f089f8b/core/src/Graphics/Vulkan/VulkanContext.h)
- [core/src/Graphics/Vulkan/VulkanContext.cpp](https://github.com/jeryllah0815/JGameEngine/blob/e027579d0c0cb4d3f9aeb7715ead6ed54f089f8b/core/src/Graphics/Vulkan/VulkanContext.cpp)
