---
type: concept
status: implemented
subsystem: vulkan
source_commit: e66743dfb552497bbb4e1f706721a7772c691171
tags:
  - jgameengine
  - vulkan
  - concept
---

# Descriptors and Uniforms

A descriptor layout describes a resource binding; a descriptor set points that binding at an actual resource. Uploading matrix bytes and updating a descriptor are different operations.

```mermaid
flowchart LR
  CPU["VulkanContext: matrices"] -->|Upload| UBO["Per-frame VulkanBuffer"]
  Pipeline["VulkanPipeline"] -->|owns| Layout["Set layout: binding 0, uniform buffer"]
  Layout -->|allocation contract| Set["Per-frame descriptor set"]
  Pool["Per-frame descriptor pool"] -->|allocates| Set
  Set -->|offset 0, range sizeof UBO| UBO
  Set -->|bound with pipeline layout| Shader["Vertex shader: set 0 / binding 0"]
```

[[VulkanPipeline]] owns the descriptor set layout and pipeline layout. Each [[VulkanFrameResource]] owns a descriptor pool, one set, and its uniform [[VulkanBuffer]]. The pool reserves one uniform-buffer descriptor and one set. Destroying the pool frees the set.

At construction, `CreateDescriptor()` writes the uniform buffer handle, offset 0, and range `sizeof(UniformBufferObject)` to binding 0. Each frame, `UpdateUniformBuffer()` changes the bytes without rewriting that descriptor, because the buffer handle and range remain the same.

[[VulkanContext]] binds the selected frame's set before `vkCmdDrawIndexed`. The layout and [[VulkanShader]] agree that binding 0 is one uniform buffer visible to the vertex stage. [[UniformBufferObject]] gives field order and [[Synchronization]] explains when CPU updates are safe.

A swapchain extent change does not resize these uniform allocations. If a format change rebuilds the pipeline, existing sets rely on the new pipeline retaining an identically defined, compatible set layout. This is true of the fixed current shader interface, not a general shader hot-reload mechanism.

## Source

- [`core/src/Graphics/Vulkan/VulkanFrameResource.cpp`](https://github.com/jeryllah0815/JGameEngine/blob/e66743dfb552497bbb4e1f706721a7772c691171/core/src/Graphics/Vulkan/VulkanFrameResource.cpp)
- [`core/src/Graphics/Vulkan/VulkanPipeline.cpp`](https://github.com/jeryllah0815/JGameEngine/blob/e66743dfb552497bbb4e1f706721a7772c691171/core/src/Graphics/Vulkan/VulkanPipeline.cpp)
- [`core/assets/shaders/Basic.glsl`](https://github.com/jeryllah0815/JGameEngine/blob/e66743dfb552497bbb4e1f706721a7772c691171/core/assets/shaders/Basic.glsl)
