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

# VulkanImGuiRenderer

Implements [[UIRenderer]]. `Init` loads Vulkan functions through the instance and configures the main render pass, viewport color format, queue and image counts. `Render` records ImGui draw data into the supplied command buffer.

`RegisterTexture` checks for [[VulkanTexture2D]] and caches a descriptor by image view. `UnregisterTexture` calls the ImGui removal API and erases that entry. During shutdown the cache is cleared and the Vulkan backend is shut down before [[ImGuiLayer]] destroys the context.

For detached windows see [[Vulkan Frame Flow]] and [[Synchronization]]. For resize see [[Swapchain Recreation]].

## Source

- [core/src/Graphics/Vulkan/VulkanImGuiRenderer.h](https://github.com/jeryllah0815/JGameEngine/blob/e027579d0c0cb4d3f9aeb7715ead6ed54f089f8b/core/src/Graphics/Vulkan/VulkanImGuiRenderer.h)
- [core/src/Graphics/Vulkan/VulkanImGuiRenderer.cpp](https://github.com/jeryllah0815/JGameEngine/blob/e027579d0c0cb4d3f9aeb7715ead6ed54f089f8b/core/src/Graphics/Vulkan/VulkanImGuiRenderer.cpp)
