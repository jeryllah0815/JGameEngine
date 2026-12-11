---
type: roadmap
status: planned
subsystem: roadmap
source_commit: e66743dfb552497bbb4e1f706721a7772c691171
tags:
  - jgameengine
  - roadmap
  - roadmap
---

# Rendering Roadmap

## Current checkpoint

[[Rendering System]] draws an animated indexed square, with perspective matrices, device-local geometry via staging, descriptors/uniforms, resize handling, and two frames in flight. [[Vulkan Frame Flow]] documents the implemented path.

## Proposed next work

1. **Texture foundation:** [[Planned VulkanImage]], memory allocation, image views, layout transitions, staging-buffer-to-image copies, a sampler, and pixel loading. Then extend [[Vertex]] with UVs and update pipeline/shader/descriptor contracts together.
2. **3D and depth:** 3D positions, a cube, depth format selection and attachments, depth testing, and safe attachment ownership across overlapping frames. Per-swapchain-image depth attachments fit the current framebuffer arrangement.
3. **Rendering interfaces:** move demo geometry, animation, and camera inputs out of [[VulkanContext]]. Introduce mesh, material, camera, and draw-submission data. [[API Boundaries]] describes the current starting point.
4. **Multiple objects and models:** per-object transforms, per-material resources, model loading, and normals.
5. **Offscreen editor viewport:** extend the minimal [[Framebuffer]] abstraction with an explicit render-target design, then display the scene texture in a dockable UI.
6. **Lighting and wider engine systems:** basic lighting, scene/ECS, assets/files, and eventually scripting.

This is a direction for a spare-time project, not a release commitment. Most of these names are concepts rather than classes that currently exist. Future graphics backends should retain [[Coordinate Conventions]] and isolate API-specific presentation and binding decisions.
