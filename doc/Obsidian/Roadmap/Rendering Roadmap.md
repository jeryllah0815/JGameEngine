---
type: roadmap
status: planned
subsystem: roadmap
source_commit: d44530d69ce4ed846cde545cb7c73d968c7edb1f
tags:
  - jgameengine
  - roadmap
---

# Rendering Roadmap

## Completed foundation

[[Asset Pipeline]] covers OBJ, RGBA8 textures, mipmaps, normal mapping and materials. [[Offscreen Rendering]] covers depth, multisampling and the sampled scene texture. [[Editor and Docking]] covers docking, platform windows and the Console. [[CPU Profiling]] covers in-editor timing and optional Tracy. [[Application Lifecycle]] covers SDL callbacks. [[Synchronization]] and [[Scene Target Resize]] cover per-slot reuse across docked and detached windows. Use [[Milestone Checks]] to revisit these features.

## Next scene milestone

[[Hybrid ECS]] uses the two horses in [[DemoScene]] as its first integration test. Begin with [[Entity Lifetime]]. Keep the [[DrawCommand]] boundary when [[Scene Graph]] supplies world transforms. Record baseline measurements using [[ECS Benchmarks]].

## Candidate work

These are design options. Their order is open.

- **Assets.** Add stable asset references and serialization. Preserve the CPU import boundary in [[MeshData]] when evaluating glTF or FBX.
- **Rendering.** Measure upload waits, main swapchain recreation and ImGui platform work separately using [[Window Performance]]. Consider GPU timestamps to separate device execution from host waits. Measure shader startup cost before introducing a cache.
- **Portability.** Exercise [[API Boundaries]] with a second backend, including platform windows and UI textures.
- **Tooling.** Extend build checks to native Windows and Linux. Revisit scripting once scene and asset lifetimes are defined.

Return to [[Home]] or [[Architecture Overview]].
