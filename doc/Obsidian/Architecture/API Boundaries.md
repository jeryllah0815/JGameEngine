---
type: concept
status: implemented
subsystem: architecture
source_commit: e66743dfb552497bbb4e1f706721a7772c691171
tags:
  - jgameengine
  - architecture
  - concept
---

# API Boundaries

## Implemented boundary

[[Application]] stores a `Unique<GraphicsContext>`. [[GraphicsContext]] exposes initialization, resize requests, frame execution via `SwapBuffers()`, and shutdown. Its factory selects [[VulkanContext]] using [[Renderer]] and [[RendererAPI]]. Only Vulkan is implemented.

[[Shader]] has a backend factory, while [[Framebuffer]] is a width/height interface implemented by [[VulkanFramebuffer]]. Neither is a complete cross-API resource specification. [[Renderer]] currently stores an enum; it is not a draw-submission layer.

## Current coupling

- `Application::Init()` selects Vulkan directly. Changing the enum after initialization does not recreate a renderer.
- `Window` selects SDL's Vulkan window flag from the same enum.
- `Shader::Create()` obtains a device through the active context's static accessor. Other Vulkan resources mostly receive dependencies explicitly.
- `VulkanContext::CreatePipeline()` directly constructs `VulkanShader` and contains a fixed demo shader interface.
- The context creates vertices/indices, computes demo matrices, and owns the animation timer.
- `GraphicsContext::Create()` currently throws `std::runtime_error` for an unsupported API; the shader factory uses [[Assertions]]. These are existing behaviors, not a new exception policy.

## Intended evolution

[[Rendering Roadmap]] proposes scene/draw data, camera, mesh, texture, and material abstractions that pass data to the backend. [[Planned VulkanImage]] will own backend image storage; it does not itself solve the generic texture interface.

Keep world math conventions from [[Coordinate Conventions]] stable. Backend projection/viewport adjustments and resource binding stay backend-specific. A Direct3D backend does not require a left-handed world or a global change to GLM defaults.

## Source

- [`core/src/Graphics/GraphicsContext.cpp`](https://github.com/jeryllah0815/JGameEngine/blob/e66743dfb552497bbb4e1f706721a7772c691171/core/src/Graphics/GraphicsContext.cpp)
- [`core/src/Graphics/Shader.cpp`](https://github.com/jeryllah0815/JGameEngine/blob/e66743dfb552497bbb4e1f706721a7772c691171/core/src/Graphics/Shader.cpp)
- [`core/src/Graphics/Renderer.h`](https://github.com/jeryllah0815/JGameEngine/blob/e66743dfb552497bbb4e1f706721a7772c691171/core/src/Graphics/Renderer.h)
- [`core/src/Graphics/Vulkan/VulkanContext.cpp`](https://github.com/jeryllah0815/JGameEngine/blob/e66743dfb552497bbb4e1f706721a7772c691171/core/src/Graphics/Vulkan/VulkanContext.cpp)
