---
type: system
status: implemented
subsystem: graphics
source_commit: 65919caa53016e43f2d040fc09d3c833cd3f4b57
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

- [core/src/Graphics/GraphicsContext.h](https://github.com/jeryllah0815/JGameEngine/blob/65919caa53016e43f2d040fc09d3c833cd3f4b57/core/src/Graphics/GraphicsContext.h)
- [core/src/Graphics/GraphicsContext.cpp](https://github.com/jeryllah0815/JGameEngine/blob/65919caa53016e43f2d040fc09d3c833cd3f4b57/core/src/Graphics/GraphicsContext.cpp)
- [core/src/Graphics/RenderFrameData.h](https://github.com/jeryllah0815/JGameEngine/blob/65919caa53016e43f2d040fc09d3c833cd3f4b57/core/src/Graphics/RenderFrameData.h)
- [core/src/Graphics/DrawCommand.h](https://github.com/jeryllah0815/JGameEngine/blob/65919caa53016e43f2d040fc09d3c833cd3f4b57/core/src/Graphics/DrawCommand.h)
- [core/src/Graphics/Vulkan/VulkanContext.h](https://github.com/jeryllah0815/JGameEngine/blob/65919caa53016e43f2d040fc09d3c833cd3f4b57/core/src/Graphics/Vulkan/VulkanContext.h)
- [core/src/Graphics/Vulkan/VulkanContext.cpp](https://github.com/jeryllah0815/JGameEngine/blob/65919caa53016e43f2d040fc09d3c833cd3f4b57/core/src/Graphics/Vulkan/VulkanContext.cpp)
