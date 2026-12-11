---
type: diagram
status: implemented
subsystem: rendering
source_commit: e66743dfb552497bbb4e1f706721a7772c691171
tags:
  - diagram
  - rendering
---

# Vulkan Frame Flow

`VulkanContext::SwapBuffers()` orchestrates the current [[Rendering System]]. [[VulkanFrameResource]] provides the reusable resources for one CPU/GPU frame slot; [[VulkanSwapChain]] provides presentation images. The two indices are independent.

| Selection | Resources |
|---|---|
| `m_CurrentFrame` (`0` or `1`) | Fence, image-available semaphore, command buffer/pool, uniform buffer, descriptor pool/set |
| Acquired `imageIndex` | Swapchain image/view, matching framebuffer, render-finished semaphore |

```mermaid
flowchart TD
    Start["SwapBuffers"] --> Usable{"Not minimized and pixel size nonzero?"}
    Usable -->|No| Defer["Mark rebuild and return"]
    Usable -->|Yes| Dirty{"Rebuild requested?"}
    Dirty -->|Yes| Recreate["RecreateSwapchain"]
    Recreate --> Rebuilt{"Recreation succeeded?"}
    Rebuilt -->|No| Return["Return without advancing slot"]
    Rebuilt -->|Yes| Frame["Select m_FrameResources[m_CurrentFrame]"]
    Dirty -->|No| Frame
    Frame --> Wait["Wait for selected frame fence"]
    Wait --> Acquire["Acquire image using this frame's image-available semaphore"]
    Acquire --> Acquired{"Acquire result?"}
    Acquired -->|Out of date| Outdate["Mark rebuild and return; fence stays signaled"]
    Acquired -->|Other error| Fatal["Assertion failure"]
    Acquired -->|Success or suboptimal| Update["Build matrices and upload selected frame's UBO"]
    Update --> Record["RecordCommandBuffer using imageIndex and selected frame"]
    Record --> Reset["Reset selected frame fence"]
    Reset --> Submit["Submit to graphics queue with selected frame fence"]
    Submit --> Present["Present acquired image"]
    Present --> Result["Mark rebuild for present out-of-date/suboptimal or acquire suboptimal"]
    Result --> Advance["Advance m_CurrentFrame modulo 2"]
```

A failed submit or an unexpected presentation result also reaches an assertion. The chart highlights the normal and expected resize paths.

## Recorded commands

[[VulkanCommandBuffer]] is reset, begun with one-time-submit usage, and records the following sequence through [[VulkanContext]]:

1. Begin the [[VulkanPipeline]] render pass with the [[VulkanFramebuffer]] selected by `imageIndex`; clear to black.
2. Bind the graphics pipeline and the selected frame's descriptor set.
3. Set dynamic viewport and scissor from the swapchain extent.
4. Bind the shared vertex/index [[VulkanBuffer]] resources.
5. Draw six `uint16_t` indices, end the render pass, then end recording.

[[UniformBufferObject]] updates happen after the frame-fence wait, before submission. The submit waits for image availability at `COLOR_ATTACHMENT_OUTPUT`, signals the image's render-finished semaphore, and associates completion with the frame's fence. Presentation waits for that render-finished semaphore.

See [[Synchronization]] for what each synchronization object proves and [[Descriptors and Uniforms]] for the shader binding. There is no per-frame `vkDeviceWaitIdle()` in this path.

## Sources

- [`core/src/Graphics/Vulkan/VulkanContext.cpp`](https://github.com/jeryllah0815/JGameEngine/blob/e66743dfb552497bbb4e1f706721a7772c691171/core/src/Graphics/Vulkan/VulkanContext.cpp)
- [`core/src/Graphics/Vulkan/VulkanFrameResource.cpp`](https://github.com/jeryllah0815/JGameEngine/blob/e66743dfb552497bbb4e1f706721a7772c691171/core/src/Graphics/Vulkan/VulkanFrameResource.cpp)
- [`core/src/Graphics/Vulkan/VulkanSwapChain.cpp`](https://github.com/jeryllah0815/JGameEngine/blob/e66743dfb552497bbb4e1f706721a7772c691171/core/src/Graphics/Vulkan/VulkanSwapChain.cpp)
