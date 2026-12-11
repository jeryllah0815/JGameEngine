---
type: class
status: implemented
subsystem: vulkan
source_commit: e66743dfb552497bbb4e1f706721a7772c691171
tags:
  - vulkan
  - reference
---

# VulkanFramebuffer

## Responsibility and interface

`Core::VulkanFramebuffer` derives from the API-neutral [[Framebuffer]] interface. Its constructor receives a logical device, render pass, image view, and extent, then creates one `VkFramebuffer` with one attachment and one layer. `GetWidth()`/`GetHeight()` implement the generic interface; `GetHandle()` exposes the Vulkan handle for command recording.

[[VulkanContext]] creates a vector of these wrappers, one per [[VulkanSwapChain]] image view. The acquired swapchain image index selects the framebuffer. It does not select [[VulkanFrameResource]], whose slot is independently cycled modulo two.

## Ownership and lifetime

The wrapper owns the framebuffer handle and borrows the device, render pass, and attachment view. It does not own the image, image view, or render pass. The destructor destroys its framebuffer. Copying is deleted; the current declarations also do not provide movement.

During [[Swapchain Recreation]], the context waits for device idle, resets frame command buffers, clears framebuffer wrappers, replaces swapchain views, and creates new wrappers. This ordering prevents framebuffers from outliving the attachment views they reference. [[VulkanPipeline]] currently owns the compatible render pass.

## Current scope

There is one presentation color attachment and no depth target or offscreen render target. The generic interface remains useful as the eventual API boundary for other framebuffer implementations; [[Rendering Roadmap]] describes offscreen rendering and depth as later work.

## Source

- Header: `core/src/Graphics/Vulkan/VulkanFramebuffer.h` ([pinned source](https://github.com/jeryllah0815/JGameEngine/blob/e66743dfb552497bbb4e1f706721a7772c691171/core/src/Graphics/Vulkan/VulkanFramebuffer.h)).
- Implementation: `core/src/Graphics/Vulkan/VulkanFramebuffer.cpp` ([pinned source](https://github.com/jeryllah0815/JGameEngine/blob/e66743dfb552497bbb4e1f706721a7772c691171/core/src/Graphics/Vulkan/VulkanFramebuffer.cpp)).
