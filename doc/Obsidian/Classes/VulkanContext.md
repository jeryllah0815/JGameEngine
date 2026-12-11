---
type: class
status: implemented
subsystem: vulkan
source_commit: e66743dfb552497bbb4e1f706721a7772c691171
tags:
  - vulkan
  - reference
---

# VulkanContext

## Responsibility

`Core::VulkanContext` implements [[GraphicsContext]] and coordinates the Vulkan backend. [[Application]] calls `Init(Window*)`, `SwapBuffers()`, `RequestResize()`, and `Shutdown()` through the graphics-context interface. The class borrows [[Window]] and owns the instance, surface, [[VulkanValidator]], [[VulkanDevice]], [[VulkanSwapChain]], [[VulkanPipeline]], framebuffers, geometry buffers, and two frame resources.

## Frame operation

`SwapBuffers()` skips minimized/zero-size windows, performs pending [[Swapchain Recreation]], selects `m_FrameResources[m_CurrentFrame]`, waits for its fence, acquires an image, updates [[UniformBufferObject]], records indexed drawing, submits, presents, and advances modulo two. See [[Vulkan Frame Flow]]. A frame-slot index selects [[VulkanFrameResource]]; the independently acquired image index selects [[VulkanFramebuffer]] and the swapchain's render-finished semaphore.

`RecordCommandBuffer(imageIndex, frame)` receives its frame explicitly. It binds the pipeline, the frame descriptor set, shared vertex/index buffers, and calls `vkCmdDrawIndexed` with six indices.

## Lifetime and current limits

`Shutdown()` waits for device idle before destroying frame resources, buffers, framebuffers, pipeline, swapchain, device, surface, debug messenger, and instance. Static accessors expose the active context's device/swapchain/pipeline; see [[API Boundaries]]. Demo geometry, timer, camera values, and animation still live here. [[Planned VulkanImage]] and textures are future work.

## Source

- Header: `core/src/Graphics/Vulkan/VulkanContext.h` ([pinned source](https://github.com/jeryllah0815/JGameEngine/blob/e66743dfb552497bbb4e1f706721a7772c691171/core/src/Graphics/Vulkan/VulkanContext.h)).
- Implementation: `core/src/Graphics/Vulkan/VulkanContext.cpp` ([pinned source](https://github.com/jeryllah0815/JGameEngine/blob/e66743dfb552497bbb4e1f706721a7772c691171/core/src/Graphics/Vulkan/VulkanContext.cpp)).
