---
type: architecture
status: implemented
subsystem: architecture
source_commit: d44530d69ce4ed846cde545cb7c73d968c7edb1f
tags:
  - jgameengine
  - architecture
  - diagram
---

# API Boundaries

[[Renderer]] holds the [[RendererAPI]] selection. [[Window]] reads it when choosing SDL flags. `GraphicsContext::Create` constructs [[VulkanContext]]. A backend change currently belongs at startup.

| Caller | Contract | Concrete work |
| --- | --- | --- |
| [[DemoScene]] | [[GraphicsContext]] resource factories | [[VulkanMesh]], [[VulkanTexture2D]] and [[VulkanMaterial]] |
| [[Application]] | [[DrawCommand]] span plus [[RenderFrameData]] | Backend casts resources, binds descriptors and submits |
| [[Application]] | `PrepareFrame` before drawing panels | Make the active slot and scene texture safe to use |
| [[ViewportPanel]] | Scene [[Texture2D]] and [[UIRenderer]] | Register a texture and give ImGui an image ID |
| [[ImGuiLayer]] | SDL3 platform integration | Select platform initialization for the active graphics API |

## Adding a backend

Implement compatible resources and context creation together. The Vulkan path checks concrete types, so mixing resources across devices or backends is unsafe. Preserve the right-handed camera and projection conventions in [[Coordinate Conventions]]. Translate differences at the backend boundary.

[[UIRenderer]] exposes `ImTextureID`. It separates graphics backends while leaving Dear ImGui in the UI contract. [[Shader]] exposes a name, and each backend still controls compilation and pipeline layout. A new backend must keep a sampled scene texture alive through its last UI read, including detached windows. See [[Synchronization]] and [[Rendering System]].

## Source

- [core/src/Graphics/Renderer.h](https://github.com/jeryllah0815/JGameEngine/blob/d44530d69ce4ed846cde545cb7c73d968c7edb1f/core/src/Graphics/Renderer.h)
- [core/src/Graphics/Renderer.cpp](https://github.com/jeryllah0815/JGameEngine/blob/d44530d69ce4ed846cde545cb7c73d968c7edb1f/core/src/Graphics/Renderer.cpp)
- [core/src/Graphics/GraphicsContext.h](https://github.com/jeryllah0815/JGameEngine/blob/d44530d69ce4ed846cde545cb7c73d968c7edb1f/core/src/Graphics/GraphicsContext.h)
- [core/src/Graphics/GraphicsContext.cpp](https://github.com/jeryllah0815/JGameEngine/blob/d44530d69ce4ed846cde545cb7c73d968c7edb1f/core/src/Graphics/GraphicsContext.cpp)
- [core/src/Core/Window.h](https://github.com/jeryllah0815/JGameEngine/blob/d44530d69ce4ed846cde545cb7c73d968c7edb1f/core/src/Core/Window.h)
- [core/src/Core/Window.cpp](https://github.com/jeryllah0815/JGameEngine/blob/d44530d69ce4ed846cde545cb7c73d968c7edb1f/core/src/Core/Window.cpp)
- [core/src/Core/UI/ImGuiLayer.h](https://github.com/jeryllah0815/JGameEngine/blob/d44530d69ce4ed846cde545cb7c73d968c7edb1f/core/src/Core/UI/ImGuiLayer.h)
- [core/src/Core/UI/ImGuiLayer.cpp](https://github.com/jeryllah0815/JGameEngine/blob/d44530d69ce4ed846cde545cb7c73d968c7edb1f/core/src/Core/UI/ImGuiLayer.cpp)
- [core/src/Core/UI/UIRenderer.h](https://github.com/jeryllah0815/JGameEngine/blob/d44530d69ce4ed846cde545cb7c73d968c7edb1f/core/src/Core/UI/UIRenderer.h)
- [core/src/Graphics/Vulkan/VulkanContext.h](https://github.com/jeryllah0815/JGameEngine/blob/d44530d69ce4ed846cde545cb7c73d968c7edb1f/core/src/Graphics/Vulkan/VulkanContext.h)
- [core/src/Graphics/Vulkan/VulkanContext.cpp](https://github.com/jeryllah0815/JGameEngine/blob/d44530d69ce4ed846cde545cb7c73d968c7edb1f/core/src/Graphics/Vulkan/VulkanContext.cpp)
