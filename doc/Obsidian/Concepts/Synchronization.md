---
type: concept
status: implemented
subsystem: graphics
source_commit: d44530d69ce4ed846cde545cb7c73d968c7edb1f
tags:
  - jgameengine
  - graphics
  - concept
  - diagram
  - vulkan
  - windowing
---

# Synchronization

The frame fence answers **can the CPU reuse this slot and replace its scene texture?** The image semaphores coordinate rendering and presentation of an acquired main image. These lifetimes can end at different times.

| Primitive | Indexed by | Use |
| --- | --- | --- |
| Initially signaled fence | [[VulkanFrameResource]] slot | `PrepareFrame` waits before target replacement, uniform writes and command buffer reuse |
| Image-available semaphore | Frame slot | Main acquire signals it. Graphics waits at `COLOR_ATTACHMENT_OUTPUT` |
| Render-finished semaphore | [[VulkanSwapchain]] image | Graphics signals it. Presentation waits on it |

A slot fence may signal before presentation consumes its semaphore. Selecting render-finished by acquired image ties reuse to reacquisition. With no main image the scene submission omits both main semaphores.

## Which submit carries the fence?

```mermaid
flowchart TD
    Ready[Slot ready for submission] --> Number{Multiple viewports?}
    Number -->|No| Single[Submit with slot fence]
    Number -->|Yes| Main[Submit without a fence]
    Main --> Present[Present main image if acquired]
    Present --> Extra[Platform work on graphics queue]
    Extra --> Tail[Empty submit with slot fence]
    Tail --> Safe[Wait before next use of this slot]
    Single --> Safe
```

`RenderFrame` resets the fence just before the initial submission on either path. The diagram follows fence placement. [[Vulkan Frame Flow]] also shows presentation and platform updates on the ordinary single-viewport path.

[[VulkanContext]] checks `ImGui::GetPlatformIO().Viewports.Size > 1` before the initial submit. The decision uses the viewport count even if a window is minimized. With multiple viewports a detached [[ViewportPanel]] can sample the scene texture after the engine’s command buffer has finished.

`InitUI` gives the ImGui Vulkan backend the **same graphics queue** used for the scene. After `RenderPlatformWindows`, an empty `vkQueueSubmit(queue, 0, nullptr, fence)` places the slot fence after the earlier queue submissions. The CPU can continue to the next slot while those reads complete. This fence says nothing about display scanout or work submitted independently to another queue.

> [!warning] If the backend changes queues
> The empty submit only covers earlier work on its queue. Add an explicit dependency for readers on any other queue before reusing the texture.

## Where waits remain

- `BuildUI → PrepareFrame → WaitUntilAvailable` protects the slot even if its dimensions are unchanged. [[Scene Target Resize]] uses that same wait.
- `RenderPlatformWindows` updates and renders ImGui viewports without an unconditional engine `WaitIdle`. The backend can still wait during its own operations.
- [[Swapchain Recreation]], UI teardown and context shutdown can wait for the entire device. [[Staging Uploads]] uses a separate queue wait.

See [[Resource Ownership]], [[CPU Profiling]] and [[Window Performance]].

## Source

- [core/src/Graphics/Vulkan/VulkanContext.h](https://github.com/jeryllah0815/JGameEngine/blob/d44530d69ce4ed846cde545cb7c73d968c7edb1f/core/src/Graphics/Vulkan/VulkanContext.h)
- [core/src/Graphics/Vulkan/VulkanContext.cpp](https://github.com/jeryllah0815/JGameEngine/blob/d44530d69ce4ed846cde545cb7c73d968c7edb1f/core/src/Graphics/Vulkan/VulkanContext.cpp)
- [core/src/Graphics/Vulkan/VulkanFrameResource.h](https://github.com/jeryllah0815/JGameEngine/blob/d44530d69ce4ed846cde545cb7c73d968c7edb1f/core/src/Graphics/Vulkan/VulkanFrameResource.h)
- [core/src/Graphics/Vulkan/VulkanFrameResource.cpp](https://github.com/jeryllah0815/JGameEngine/blob/d44530d69ce4ed846cde545cb7c73d968c7edb1f/core/src/Graphics/Vulkan/VulkanFrameResource.cpp)
- [core/src/Graphics/Vulkan/VulkanSwapchain.h](https://github.com/jeryllah0815/JGameEngine/blob/d44530d69ce4ed846cde545cb7c73d968c7edb1f/core/src/Graphics/Vulkan/VulkanSwapchain.h)
- [core/src/Graphics/Vulkan/VulkanSwapchain.cpp](https://github.com/jeryllah0815/JGameEngine/blob/d44530d69ce4ed846cde545cb7c73d968c7edb1f/core/src/Graphics/Vulkan/VulkanSwapchain.cpp)
- [core/src/Graphics/Vulkan/VulkanImGuiRenderer.cpp](https://github.com/jeryllah0815/JGameEngine/blob/d44530d69ce4ed846cde545cb7c73d968c7edb1f/core/src/Graphics/Vulkan/VulkanImGuiRenderer.cpp)
