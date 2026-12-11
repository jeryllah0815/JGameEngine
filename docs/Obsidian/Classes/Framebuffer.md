---
type: class
status: implemented
subsystem: rendering
source_commit: e66743dfb552497bbb4e1f706721a7772c691171
tags:
  - jgameengine
  - rendering
  - class
---

# Framebuffer

`Core::Framebuffer` currently exposes a virtual destructor plus pure virtual `GetWidth()` and `GetHeight()`. [[VulkanFramebuffer]] implements it for swapchain-backed rendering.

There is no active generic framebuffer factory, attachment specification, texture ownership, resizing implementation, or offscreen render-target API. `Framebuffer.cpp` contains a commented-out factory sketch; that sketch is not working functionality.

[[VulkanContext]] constructs concrete Vulkan framebuffers directly, supplying the logical device, render pass, image view, and extent. The swapchain image view remains owned by [[VulkanSwapChain]]. See [[Resource Ownership]] and [[Swapchain Recreation]].

An editor viewport that renders into a texture is a future use for a broader render-target abstraction. That would involve [[Planned VulkanImage]] and the [[Rendering Roadmap]] rather than making this class own swapchain images.

## Source

- [`core/src/Graphics/Framebuffer.h`](https://github.com/jeryllah0815/JGameEngine/blob/e66743dfb552497bbb4e1f706721a7772c691171/core/src/Graphics/Framebuffer.h)
- [`core/src/Graphics/Framebuffer.cpp`](https://github.com/jeryllah0815/JGameEngine/blob/e66743dfb552497bbb4e1f706721a7772c691171/core/src/Graphics/Framebuffer.cpp)
- [`core/src/Graphics/Vulkan/VulkanFramebuffer.h`](https://github.com/jeryllah0815/JGameEngine/blob/e66743dfb552497bbb4e1f706721a7772c691171/core/src/Graphics/Vulkan/VulkanFramebuffer.h)
