---
type: class
status: implemented
subsystem: vulkan
source_commit: 65919caa53016e43f2d040fc09d3c833cd3f4b57
tags:
  - jgameengine
  - vulkan
  - class
---

# VulkanSwapchainRenderPass

Owns the main UI render pass. A single color attachment matches the main [[VulkanSwapchain]] format and ends in `VK_IMAGE_LAYOUT_PRESENT_SRC_KHR`. [[VulkanContext]] supplies per-image framebuffers and invokes [[VulkanImGuiRenderer]] inside this pass.

There is no scene depth or multisample attachment here. Those belong to [[VulkanRenderTarget]]. A format change replaces the presentation pass. See [[Offscreen Rendering]] and [[Swapchain Recreation]].

## Source

- [core/src/Graphics/Vulkan/VulkanSwapchainRenderPass.h](https://github.com/jeryllah0815/JGameEngine/blob/65919caa53016e43f2d040fc09d3c833cd3f4b57/core/src/Graphics/Vulkan/VulkanSwapchainRenderPass.h)
- [core/src/Graphics/Vulkan/VulkanSwapchainRenderPass.cpp](https://github.com/jeryllah0815/JGameEngine/blob/65919caa53016e43f2d040fc09d3c833cd3f4b57/core/src/Graphics/Vulkan/VulkanSwapchainRenderPass.cpp)
