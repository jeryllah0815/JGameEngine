---
type: diagram
status: implemented
subsystem: architecture
source_commit: e66743dfb552497bbb4e1f706721a7772c691171
tags:
  - diagram
  - architecture
---

# Resource Ownership

[[VulkanContext]] orchestrates GPU lifetime. C++ ownership and Vulkan handle dependencies are related but different: a wrapper can own a Vulkan handle while borrowing the `VkDevice` used to destroy it.

## Ownership map

```mermaid
flowchart TD
    App["Application"] -->|owns| Win["Window / SDL_Window"]
    App -->|owns via GraphicsContext| Context["VulkanContext"]
    Context -->|owns| Root["VkInstance and VkSurfaceKHR"]
    Context -->|member| Device["VulkanDevice / VkDevice"]
    Context -->|member| Validator["VulkanValidator / debug messenger"]
    Context -->|member| Swap["VulkanSwapChain"]
    Context -->|member| Pipeline["VulkanPipeline"]
    Context -->|owns wrappers| FB["One VulkanFramebuffer per swapchain image"]
    Context -->|owns wrappers| Frames["Two VulkanFrameResource slots"]
    Context -->|owns wrappers| Geometry["Vertex and index VulkanBuffer"]
    Swap -->|owns handles| Views["Image views and per-image render-finished semaphores"]
    Swap -->|owns handle| Chain["VkSwapchainKHR"]
    Frames -->|owns wrapper| Commands["VulkanCommandBuffer / command pool"]
    Frames -->|owns wrapper| UBO["Uniform VulkanBuffer"]
    Frames -->|owns handles| Sync["Fence and image-available semaphore"]
    Frames -->|owns pool| Sets["Descriptor pool and its allocated set"]
    Pipeline -->|owns handles| PipeHandles["Pipeline, pipeline layout, descriptor set layout, render pass"]
```

[[Window]] is borrowed by [[VulkanContext]] and [[VulkanSwapChain]]. The swapchain also borrows a [[VulkanDevice]] wrapper. Most resource wrappers store a borrowed raw logical-device handle; they must be destroyed before `VulkanDevice::Shutdown()`.

[[VulkanDevice]] selects a physical device and obtains queue handles; these are not separately destroyed by the engine. Its logical device is explicitly destroyed. Swapchain images are owned by the Vulkan swapchain, while their engine-created image views are explicitly destroyed. [[VulkanFramebuffer]] receives a borrowed render pass and attachment view and owns only its framebuffer handle. Referenced attachments must remain alive while the framebuffer is used.

## Normal explicit teardown

```mermaid
flowchart TD
    Wait["Wait for device idle"] --> Frames["Destroy both frame resources"]
    Frames --> Geometry["Destroy index then vertex buffers"]
    Geometry --> FB["Clear framebuffers"]
    FB --> Pipeline["Shutdown pipeline and its layouts/render pass"]
    Pipeline --> Swap["Shutdown swapchain resources"]
    Swap --> Device["Shutdown logical device"]
    Device --> Surface["Destroy surface"]
    Surface --> Validation["Destroy debug messenger"]
    Validation --> Instance["Destroy instance"]
    Instance --> Window["Application destroys SDL window"]
    Window --> SDL["SDL_Quit"]
```

[[VulkanFrameResource]] first destroys its descriptor pool (which frees its set), then its uniform buffer, synchronization handles, and command-buffer wrapper. [[VulkanCommandBuffer]] destroys its pool, which frees its command buffer. [[VulkanBuffer]] destroys its buffer before freeing bound memory. [[VulkanShader]] modules are temporary during pipeline creation and are not part of final context teardown.

## RAII and explicit shutdown

[[VulkanContext]], [[VulkanSwapChain]], buffers, frame resources, command buffers, framebuffers, and shaders invoke relevant cleanup from destructors. Device and pipeline destructors are defaulted; their Vulkan cleanup depends on the explicit `Shutdown()` calls above. The validation messenger likewise has an explicit shutdown path. Calling a raw-handle wrapper destructor never implicitly proves that GPU work has finished.

Declaration order helps express dependencies, but GPU completion and the explicit orchestration remain necessary. [[Core Types]] explains `Unique<T>`/`Shared<T>`. [[Synchronization]] covers in-flight safety, [[Swapchain Recreation]] documents partial teardown, and [[Class Relationships]] charts the C++ relationships.

## Sources

- [`core/src/Core/Application.cpp`](https://github.com/jeryllah0815/JGameEngine/blob/e66743dfb552497bbb4e1f706721a7772c691171/core/src/Core/Application.cpp)
- [`core/src/Graphics/Vulkan/VulkanContext.cpp`](https://github.com/jeryllah0815/JGameEngine/blob/e66743dfb552497bbb4e1f706721a7772c691171/core/src/Graphics/Vulkan/VulkanContext.cpp)
- [`core/src/Graphics/Vulkan/VulkanFrameResource.cpp`](https://github.com/jeryllah0815/JGameEngine/blob/e66743dfb552497bbb4e1f706721a7772c691171/core/src/Graphics/Vulkan/VulkanFrameResource.cpp)
- [`core/src/Graphics/Vulkan/VulkanSwapChain.cpp`](https://github.com/jeryllah0815/JGameEngine/blob/e66743dfb552497bbb4e1f706721a7772c691171/core/src/Graphics/Vulkan/VulkanSwapChain.cpp)
- [`core/src/Graphics/Vulkan/VulkanDevice.h`](https://github.com/jeryllah0815/JGameEngine/blob/e66743dfb552497bbb4e1f706721a7772c691171/core/src/Graphics/Vulkan/VulkanDevice.h)
- [`core/src/Graphics/Vulkan/VulkanPipeline.h`](https://github.com/jeryllah0815/JGameEngine/blob/e66743dfb552497bbb4e1f706721a7772c691171/core/src/Graphics/Vulkan/VulkanPipeline.h)
