---
type: index
status: snapshot
subsystem: architecture
source_commit: 824db8f461624149f05616e488c13f7c1dcd1824
tags:
  - jgameengine
  - architecture
  - index
---

# Home

A field guide to the JGameEngine editor and its C++23 runtime. The source links follow [refactor/sdl-main-callbacks at d44530d](https://github.com/jeryllah0815/JGameEngine/tree/d44530d69ce4ed846cde545cb7c73d968c7edb1f).

> [!tip] What should I see?
> [[DemoScene]] draws the same textured horse twice. The two materials use different normal strengths. Hold the right mouse button over the image to look around. Move with W/A/S/D and Q/E. Release the button or press Escape to leave camera mode.

## Trace a feature

| Start with a question | Follow these notes |
| --- | --- |
| Who owns the editor? | [[Architecture Overview]] → [[Application Lifecycle]] → [[Class Relationships]] |
| How does the scene reach a panel? | [[Vulkan Frame Flow]] → [[Offscreen Rendering]] → [[ViewportPanel]] |
| What keeps ticking while I move or minimize a window? | [[Core Runtime]] → [[Event System]] → [[Application Lifecycle]] |
| Why did a resize rebuild something? | [[Swapchain Recreation]] → [[Scene Target Resize]] → [[Synchronization]] |
| Why do detached panels come forward together? | [[Detached Windows]] → [[ImGuiLayer]] → [[Editor and Docking]] |
| Where did a drag or focus spike come from? | [[Window Performance]] → [[CPU Profiling]] → [[Milestone Checks]] |
| How does an OBJ become a draw? | [[Asset Pipeline]] → [[Buffer Upload Flow]] → [[Descriptors and Uniforms]] |
| Where does input go? | [[Event System]] → [[FreeCameraController]] → [[Coordinate Conventions]] |
| Which function took the most time? | [[CPU Profiling]] → [[ProfilerPanel]] → [[ProfileHierarchy]] |
| Where does a log line go? | [[Logger]] → [[ConsolePanel]] |
| How would I add a backend? | [[API Boundaries]] → [[Rendering System]] → [[Rendering Roadmap]] |

## Current ECS milestone

[[ECS System]] describes the implemented sparse-set foundation. Follow [[Registry]], [[ComponentStorage]], [[EntityCommandBuffer]] and [[EditContext]] for the APIs, and [[ECS Ownership and Lifetimes]] for invalidation and teardown. [[ECS Verification]] records 9I results and remaining platform checks. [[Hybrid ECS]] and [[Scene Graph]] describe future work. The current editor still uses [[DemoScene]].

## Work on the engine

Start with [[Build and Dependencies]] and [[Milestone Checks]]. Use [[Editor and Docking]] to add a panel. Follow [[Resource Ownership]] before changing resource lifetimes. Open [Architecture.canvas](Architecture.canvas) for the movable map, [[Diagram Exports]] for standalone diagrams and [[Obsidian Guide]] for graph filters.
