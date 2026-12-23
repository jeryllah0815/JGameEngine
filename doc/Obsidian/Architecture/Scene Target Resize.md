---
type: architecture
status: implemented
subsystem: graphics
source_commit: d44530d69ce4ed846cde545cb7c73d968c7edb1f
tags:
  - jgameengine
  - architecture
  - vulkan
  - windowing
  - diagram
---

# Scene Target Resize

Dragging a divider changes the number of pixels [[ViewportPanel]] wants. The scene uses two [[VulkanRenderTarget]] objects, one per frame slot. [[VulkanContext]] accepts one desired size for both, then updates each target when its slot becomes available.

## Three sizes to watch

| Value | Meaning |
| --- | --- |
| `m_PendingOffscreenExtent` | Latest valid panel request after clamping. A zero extent here means no request is queued |
| `m_OffscreenExtent` | Accepted size used to create targets and record the scene pass |
| `GetSceneColorTexture()` dimensions | Actual size of the current slot. The UI and camera use this texture |

`ViewportPanel::OnDraw` multiplies the available width and height by the hosting viewport’s framebuffer scale. `RequestSceneResize` ignores zero dimensions. `ClampSceneExtent` scales both axes by the same factor to respect [[VulkanDevice]] limits, floors the result and keeps each axis at least one pixel. A request matching the accepted size clears an older pending request.

```mermaid
flowchart TD
    Panel[Latest clamped request] --> Due{Pending size due?}
    Prep[PrepareFrame waits for slot] --> Due
    Due -->|Yes| Accept[Accept size and set 50 ms timer]
    Due -->|No| Keep[Keep accepted size]
    Accept --> Compare{Slot matches size?}
    Keep --> Compare
    Compare -->|No| Remove[Unregister old ImGui texture]
    Remove --> Replace[Replace only this slot target]
    Compare -->|Yes| Reuse[Keep slot target]
    Replace --> Use[Use slot texture for UI and camera]
    Reuse --> Use
```

## A resize across two slots

Suppose both textures are 800 × 450 and the panel requests 600 × 600. These are illustrative pixel sizes. Assume both sizes are supported, the deadline has passed and the panel stays square.

| Moment | Accepted | Slot 0 | Slot 1 | What happens |
| --- | --- | --- | --- | --- |
| Panel drawn in slot 0 | 800 × 450 | 800 × 450 | 800 × 450 | Queue 600 × 600. Fit the existing image |
| Next preparation, slot 1 | 600 × 600 | 800 × 450 | 600 × 600 | Wait for slot 1, accept the request and replace its target |
| Following preparation, slot 0 | 600 × 600 | 600 × 600 | 600 × 600 | Slot 0 catches up even though the request is already clear |

**Why compare on every preparation?** The 50 ms interval controls when a new size is accepted. Both slots can adopt that size on consecutive frames within the interval. Checking only while a request is pending would leave one slot drawing at the old size.

`PrepareFrame` runs before ImGui records any image reference for this tick. The [[VulkanFrameResource]] fence covers earlier uses, including detached readers on the graphics queue. [[VulkanImGuiRenderer]] unregisters the old descriptor before the target is destroyed. The replacement receives a new registration when the panel draws. The other slot can stay in flight.

Follow [[Synchronization]] for fence placement, [[Offscreen Rendering]] for attachments and [[Window Performance]] for a capture. The separate [[Swapchain Recreation]] path handles main-window pixels.

## Source

- [editor/src/Panels/ViewportPanel.cpp](https://github.com/jeryllah0815/JGameEngine/blob/d44530d69ce4ed846cde545cb7c73d968c7edb1f/editor/src/Panels/ViewportPanel.cpp)
- [core/src/Core/Application.cpp](https://github.com/jeryllah0815/JGameEngine/blob/d44530d69ce4ed846cde545cb7c73d968c7edb1f/core/src/Core/Application.cpp)
- [core/src/Graphics/Vulkan/VulkanContext.h](https://github.com/jeryllah0815/JGameEngine/blob/d44530d69ce4ed846cde545cb7c73d968c7edb1f/core/src/Graphics/Vulkan/VulkanContext.h)
- [core/src/Graphics/Vulkan/VulkanContext.cpp](https://github.com/jeryllah0815/JGameEngine/blob/d44530d69ce4ed846cde545cb7c73d968c7edb1f/core/src/Graphics/Vulkan/VulkanContext.cpp)
- [core/src/Graphics/Vulkan/VulkanFrameResource.cpp](https://github.com/jeryllah0815/JGameEngine/blob/d44530d69ce4ed846cde545cb7c73d968c7edb1f/core/src/Graphics/Vulkan/VulkanFrameResource.cpp)
- [core/src/Graphics/Vulkan/VulkanImGuiRenderer.cpp](https://github.com/jeryllah0815/JGameEngine/blob/d44530d69ce4ed846cde545cb7c73d968c7edb1f/core/src/Graphics/Vulkan/VulkanImGuiRenderer.cpp)
- [core/src/Graphics/Vulkan/VulkanRenderTarget.cpp](https://github.com/jeryllah0815/JGameEngine/blob/d44530d69ce4ed846cde545cb7c73d968c7edb1f/core/src/Graphics/Vulkan/VulkanRenderTarget.cpp)
