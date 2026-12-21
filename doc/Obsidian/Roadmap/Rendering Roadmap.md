---
type: roadmap
status: planned
subsystem: roadmap
source_commit: e027579d0c0cb4d3f9aeb7715ead6ed54f089f8b
tags:
  - jgameengine
  - roadmap
  - roadmap
---

# Rendering Roadmap

## Completed foundation

[[Asset Pipeline]] covers OBJ, RGBA8 textures, mipmaps, normal mapping and materials. [[Offscreen Rendering]] covers depth, multisampling and the sampled scene texture. [[Editor and Docking]] covers docking, platform windows and the Console. Use [[Milestone Checks]] to revisit these features.

## Candidate work

These are design options. Their order is open.

- **Scene data.** Replace the fixed [[DemoScene]] with editable entities and components. Connect selection in Hierarchy to Inspector and generate [[DrawCommand]] records from scene state.
- **Assets.** Add stable asset references and serialization. Preserve the CPU import boundary in [[MeshData]] when evaluating glTF or FBX.
- **Rendering.** Profile the immediate upload waits and the detached-window wait in [[Synchronization]]. Track secondary reads before changing resource reuse. Measure shader startup cost before introducing a cache.
- **Portability.** Exercise [[API Boundaries]] with a second backend, including platform windows and UI textures.
- **Tooling.** Extend build checks to native Windows and Linux. Revisit scripting once scene and asset lifetimes are defined.

Return to [[Home]] or [[Architecture Overview]].
