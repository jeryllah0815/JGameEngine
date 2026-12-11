---
type: index
status: snapshot
subsystem: architecture
source_commit: e66743dfb552497bbb4e1f706721a7772c691171
tags:
  - jgameengine
  - architecture
  - index
---

# JGameEngine

A source-based notebook for a personal C++20 engine project. Start here, follow the links, and use the local graph on any class to see its neighbours.

> [!info] Documented snapshot
> These notes describe `dev` at `e66743d` (2026-12-10). The running demo is an indexed, coloured square rotating through a perspective camera, using two frames in flight. The repository has no implemented texture-image class, editor docking UI, ECS, or scripting yet. Proposed work is marked **planned**.

## Explore

- [[Architecture Overview]] — system boundaries and a high-level map.
- [[Class Relationships]] — inheritance, composition, and borrowed dependencies.
- [[Application Lifecycle]] — initialization, SDL event handling, and shutdown.
- [[Vulkan Frame Flow]] — acquisition, recording, submission, and presentation.
- [[Resource Ownership]] — who creates and destroys GPU resources.
- [[Swapchain Recreation]] and [[Buffer Upload Flow]] — the two important supporting flows.

## Systems and reference

- [[Core Runtime]] and [[Event System]].
- [[Rendering System]], [[Synchronization]], and [[Descriptors and Uniforms]].
- [[Math and Coordinates]] and [[Coordinate Conventions]].
- [[Build and Dependencies]].
- [[API Boundaries]] and [[Rendering Roadmap]].

## Using this notebook

Read [[Obsidian Guide]] for opening the vault, graph filters, diagram controls, and validation. [Open the architecture canvas](Architecture.canvas) for a movable map of the main classes. [[Diagram Exports]] contains standalone SVG copies for zooming and sharing.

These notes document the source; they do not claim a complete renderer abstraction or replace runtime validation. `DEVLOG.md` at the repository root is an older log and is not the source of truth for this snapshot.
