---
type: class
status: implemented
subsystem: vulkan
source_commit: d44530d69ce4ed846cde545cb7c73d968c7edb1f
tags:
  - jgameengine
  - vulkan
  - class
---

# VulkanImGuiRenderer

Implements [[UIRenderer]]. `Init` loads Vulkan functions through the instance and configures the main render pass, viewport color format, queue and image counts. `Render` records ImGui draw data into the supplied command buffer.

`RegisterTexture` checks for [[VulkanTexture2D]] and caches a descriptor by image view. `UnregisterTexture` calls the ImGui removal API and erases that entry. During shutdown the cache is cleared and the Vulkan backend is shut down before [[ImGuiLayer]] destroys the context.

[[Scene Target Resize]] unregisters the current slot’s old texture after waiting for its fence. [[ViewportPanel]] registers the replacement when it draws. Detached windows share the scene graphics queue. See [[Vulkan Frame Flow]], [[Synchronization]] and [[Swapchain Recreation]].

## Source

- [core/src/Graphics/Vulkan/VulkanImGuiRenderer.h](https://github.com/jeryllah0815/JGameEngine/blob/d44530d69ce4ed846cde545cb7c73d968c7edb1f/core/src/Graphics/Vulkan/VulkanImGuiRenderer.h)
- [core/src/Graphics/Vulkan/VulkanImGuiRenderer.cpp](https://github.com/jeryllah0815/JGameEngine/blob/d44530d69ce4ed846cde545cb7c73d968c7edb1f/core/src/Graphics/Vulkan/VulkanImGuiRenderer.cpp)
