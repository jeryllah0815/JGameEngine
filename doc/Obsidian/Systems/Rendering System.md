---
type: system
status: implemented
subsystem: rendering
source_commit: e66743dfb552497bbb4e1f706721a7772c691171
tags:
  - jgameengine
  - rendering
  - system
---

# Rendering System

[[Renderer]] stores the selected [[RendererAPI]]. [[Application]] asks [[GraphicsContext]] for a backend; [[VulkanContext]] coordinates the implementation.

## Current draw

Four [[Vertex]] values and six `uint16_t` indices form an indexed square. [[VulkanBuffer]] stores device-local geometry, uploaded through [[Vulkan Utility]]. [[VulkanShader]] compiles `Basic.glsl`; [[VulkanPipeline]] defines vertex input, a colour-only render pass, dynamic viewport/scissor, descriptor layout, and rasterization state.

Two [[VulkanFrameResource]] objects each own command/synchronization resources and a uniform buffer. The per-frame [[UniformBufferObject]] holds model, view, and projection matrices. [[VulkanFramebuffer]] objects are selected by acquired swapchain image, not by frame slot.

## Follow the work

- [[Vulkan Frame Flow]] — the frame loop.
- [[Buffer Upload Flow]] and [[Staging Uploads]] — geometry transfer.
- [[Descriptors and Uniforms]] — shader resource access.
- [[Synchronization]] — fences, semaphores, and barriers.
- [[Swapchain Recreation]] — resize and out-of-date handling.

## Scope

There are no textures, depth attachments, model loaders, generic mesh/material submission, or dockable editor viewport at this snapshot. The generic [[Framebuffer]] currently supplies dimensions only. See [[Rendering Roadmap]] for the proposed order of work.

## Source

- [`core/src/Graphics/Vulkan/VulkanContext.cpp`](https://github.com/jeryllah0815/JGameEngine/blob/e66743dfb552497bbb4e1f706721a7772c691171/core/src/Graphics/Vulkan/VulkanContext.cpp)
- [`core/assets/shaders/Basic.glsl`](https://github.com/jeryllah0815/JGameEngine/blob/e66743dfb552497bbb4e1f706721a7772c691171/core/assets/shaders/Basic.glsl)
