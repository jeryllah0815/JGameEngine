---
type: index
status: snapshot
subsystem: architecture
source_commit: 65919caa53016e43f2d040fc09d3c833cd3f4b57
tags:
  - jgameengine
  - architecture
  - index
---

# Home

A field guide to the JGameEngine editor and its C++20 runtime. The source links follow [feature/profiler at 65919ca](https://github.com/jeryllah0815/JGameEngine/tree/65919caa53016e43f2d040fc09d3c833cd3f4b57).

> [!tip] What should I see?
> [[DemoScene]] draws the same textured horse twice. The two materials use different normal strengths. Hold the right mouse button over the image to look around. Move with W/A/S/D and Q/E. Release the button or press Escape to leave camera mode.

## Trace a feature

| Start with a question | Follow these notes |
| --- | --- |
| Who owns the editor? | [[Architecture Overview]] → [[Application Lifecycle]] → [[Class Relationships]] |
| How does the scene reach a panel? | [[Vulkan Frame Flow]] → [[Offscreen Rendering]] → [[ViewportPanel]] |
| Why are there two kinds of resize? | [[Swapchain Recreation]] → [[Synchronization]] → [[Resource Ownership]] |
| How does an OBJ become a draw? | [[Asset Pipeline]] → [[Buffer Upload Flow]] → [[Descriptors and Uniforms]] |
| Where does input go? | [[Event System]] → [[FreeCameraController]] → [[Coordinate Conventions]] |
| Which function took the most time? | [[CPU Profiling]] → [[ProfilerPanel]] → [[ProfileHierarchy]] |
| Where does a log line go? | [[Logger]] → [[ConsolePanel]] |
| How would I add a backend? | [[API Boundaries]] → [[Rendering System]] → [[Rendering Roadmap]] |

## Work on the engine

Start with [[Build and Dependencies]] and [[Milestone Checks]]. Use [[Editor and Docking]] to add a panel. Open [Architecture.canvas](Architecture.canvas) for the movable map, [[Diagram Exports]] for standalone diagrams and [[Obsidian Guide]] for graph filters.
