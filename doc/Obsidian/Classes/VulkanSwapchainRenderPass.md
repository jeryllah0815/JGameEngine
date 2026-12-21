---
type: class
status: implemented
subsystem: vulkan
source_commit: e027579d0c0cb4d3f9aeb7715ead6ed54f089f8b
tags:
  - jgameengine
  - vulkan
  - class
---

# VulkanSwapchainRenderPass

Owns the main UI render pass. A single color attachment matches the main [[VulkanSwapchain]] format and ends in `VK_IMAGE_LAYOUT_PRESENT_SRC_KHR`. [[VulkanContext]] supplies per-image framebuffers and invokes [[VulkanImGuiRenderer]] inside this pass.

There is no scene depth or multisample attachment here. Those belong to [[VulkanRenderTarget]]. A format change replaces the presentation pass. See [[Offscreen Rendering]] and [[Swapchain Recreation]].

## Source

- [core/src/Graphics/Vulkan/VulkanSwapchainRenderPass.h](https://github.com/jeryllah0815/JGameEngine/blob/e027579d0c0cb4d3f9aeb7715ead6ed54f089f8b/core/src/Graphics/Vulkan/VulkanSwapchainRenderPass.h)
- [core/src/Graphics/Vulkan/VulkanSwapchainRenderPass.cpp](https://github.com/jeryllah0815/JGameEngine/blob/e027579d0c0cb4d3f9aeb7715ead6ed54f089f8b/core/src/Graphics/Vulkan/VulkanSwapchainRenderPass.cpp)
