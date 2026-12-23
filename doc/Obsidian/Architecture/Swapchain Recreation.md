---
type: architecture
status: implemented
subsystem: architecture
source_commit: d44530d69ce4ed846cde545cb7c73d968c7edb1f
tags:
  - jgameengine
  - architecture
  - diagram
  - windowing
  - vulkan
---

# Swapchain Recreation

The editor has three places where a window resize can cost time. Only a main rebuild produces the engine log `Swapchain recreated at …`.

| What changed? | Owner | Response |
| --- | --- | --- |
| Main window drawable pixels | [[VulkanContext]] and [[VulkanSwapchain]] | Queue a main swapchain update |
| Scene panel content or framebuffer scale | [[ViewportPanel]] and [[VulkanContext]] | Queue a [[Scene Target Resize]] for the offscreen image |
| Detached native window | Dear ImGui SDL3 and Vulkan backends | Update that platform window’s presentation resources |

A single drag can affect two rows. For example, resizing the main window also changes the size of a docked scene panel. The main and scene paths each track a separate 50 ms interval.

## Main window decisions

```mermaid
flowchart TD
    Start[RenderFrame] --> Visible{Main window drawable?}
    Visible -->|No| Skip[Skip main pass and keep pending state]
    Visible -->|Yes| Reason{SwapchainUpdate}
    Reason -->|None| Acquire[Try acquire]
    Reason -->|Resize| Match{Extent already matches?}
    Match -->|Yes| Cancel[Clear resize request]
    Cancel --> Acquire
    Match -->|No| Due{Main deadline reached?}
    Reason -->|Suboptimal| Due
    Due -->|No| Acquire
    Reason -->|OutOfDate| Rebuild[Try RecreateSwapchain]
    Due -->|Yes| Rebuild
    Rebuild -->|No usable extent| Skip
    Rebuild -->|Compatible| Acquire
    Rebuild -->|UI settings changed| Restart[Return and restart UI next tick]
```

- **Resize.** A main `SDL_EVENT_WINDOW_PIXEL_SIZE_CHANGED` calls `RequestResize`. It only promotes `None`, preserving any pending Vulkan status. A matching extent cancels a plain resize.
- **Suboptimal.** `VK_SUBOPTIMAL_KHR` on acquire supplies a usable image. Submit and present it. A suboptimal acquire or present schedules a rebuild, subject to the deadline.
- **OutOfDate.** `VK_ERROR_OUT_OF_DATE_KHR` on acquire supplies no image. Skip the main pass and present for that tick. Out-of-date on either acquire or present takes priority and bypasses the interval at the next drawable opportunity.
- **None.** A successful rebuild clears the request and sets `m_NextResizeMs` to the completion time plus 50 ms. Continued dragging can produce several rebuilds. Requests do not restart the timer on every event.

While an ordinary rebuild is pending, `RecordUIPass` temporarily sets `ImDrawData::FramebufferScale` to swapchain pixels divided by positive display dimensions. It restores the original value after drawing the main UI.

## What a rebuild replaces

1. Query fresh surface capabilities and choose the extent. Defer if minimized or zero-sized.
2. Call `WaitIdle` and reset the frame command buffers. Clear the main framebuffers before releasing the views and replacing the swapchain.
3. Rebuild [[VulkanSwapchainRenderPass]] only if the format changed, then create the main framebuffers.
4. Compare format, actual image count and the effective minimum `max(2, surface minimum)`. A change requires a UI restart. `RenderFrame` returns before acquire or fence reset. The next `BuildUI` shuts down the UI renderer, restarts the SDL backend and initializes the renderer again.

See [[Swapchain]], [[Vulkan Frame Flow]] and [[Window Performance]].

## Source

- [core/src/Core/Application.h](https://github.com/jeryllah0815/JGameEngine/blob/d44530d69ce4ed846cde545cb7c73d968c7edb1f/core/src/Core/Application.h)
- [core/src/Core/Application.cpp](https://github.com/jeryllah0815/JGameEngine/blob/d44530d69ce4ed846cde545cb7c73d968c7edb1f/core/src/Core/Application.cpp)
- [editor/src/Panels/ViewportPanel.h](https://github.com/jeryllah0815/JGameEngine/blob/d44530d69ce4ed846cde545cb7c73d968c7edb1f/editor/src/Panels/ViewportPanel.h)
- [editor/src/Panels/ViewportPanel.cpp](https://github.com/jeryllah0815/JGameEngine/blob/d44530d69ce4ed846cde545cb7c73d968c7edb1f/editor/src/Panels/ViewportPanel.cpp)
- [core/src/Graphics/Vulkan/VulkanContext.h](https://github.com/jeryllah0815/JGameEngine/blob/d44530d69ce4ed846cde545cb7c73d968c7edb1f/core/src/Graphics/Vulkan/VulkanContext.h)
- [core/src/Graphics/Vulkan/VulkanContext.cpp](https://github.com/jeryllah0815/JGameEngine/blob/d44530d69ce4ed846cde545cb7c73d968c7edb1f/core/src/Graphics/Vulkan/VulkanContext.cpp)
- [core/src/Graphics/Vulkan/VulkanSwapchain.h](https://github.com/jeryllah0815/JGameEngine/blob/d44530d69ce4ed846cde545cb7c73d968c7edb1f/core/src/Graphics/Vulkan/VulkanSwapchain.h)
- [core/src/Graphics/Vulkan/VulkanSwapchain.cpp](https://github.com/jeryllah0815/JGameEngine/blob/d44530d69ce4ed846cde545cb7c73d968c7edb1f/core/src/Graphics/Vulkan/VulkanSwapchain.cpp)
- [core/src/Graphics/Vulkan/VulkanDevice.h](https://github.com/jeryllah0815/JGameEngine/blob/d44530d69ce4ed846cde545cb7c73d968c7edb1f/core/src/Graphics/Vulkan/VulkanDevice.h)
- [core/src/Graphics/Vulkan/VulkanDevice.cpp](https://github.com/jeryllah0815/JGameEngine/blob/d44530d69ce4ed846cde545cb7c73d968c7edb1f/core/src/Graphics/Vulkan/VulkanDevice.cpp)
