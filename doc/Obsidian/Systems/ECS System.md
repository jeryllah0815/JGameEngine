---
type: system
status: implemented
subsystem: ecs
source_commit: 824db8f461624149f05616e488c13f7c1dcd1824
tags:
  - jgameengine
  - ecs
  - system
---

# ECS System

The current ECS is a single-threaded sparse-set implementation under `Core::ECS`. [[Registry]] owns entity lifetime and committed component storage. [[EntityCommandBuffer]] records structural changes. [[EditContext]] makes pending additions immediately available within one editing phase. The engine targets C++23, including explicit object parameters used to share const and mutable access implementations.

The editor still renders through [[DemoScene]]. ECS-backed rendering, scene ownership, persistent serialization, a scene graph and archetypes remain future work in [[Hybrid ECS]] and [[Scene Graph]].

## Choose an access path

| Need | API | Visibility and lifetime |
| --- | --- | --- |
| Change committed structure outside iteration | Registry | Immediate, guarded against recursive mutation |
| Record structural changes during iteration | EntityCommandBuffer | Committed at the next accepted playback |
| Add, retrieve and edit pending components | EditContext | Pending membership visible through that context |
| Process components | Registry.ForEach | Direct component references for the callback duration |

A component is an ordinary data type with no required base class. ComponentStorage requires nothrow move construction and assignment. Wrap a boolean in a component struct. Entity identity is local to one registry, as explained in [[Entity Lifetime]].

## Implementation layout

| Path under core/src/ECS | Responsibility |
| --- | --- |
| Entity.h | Index, generation and EntityHash |
| ComponentType.h and ComponentType.cpp | Process-local type IDs and registration |
| Registry.h | Slots, recycling, ownership, query dispatch and guards |
| Storage/ | Dense components, sparse indices and memory accounting |
| Commands/ | Queued operations and weak pending-payload access |
| Editing/ | EditContext and ComponentHandle |
| Detail/EditEntry.h | Internal typed entries resolving committed or pending components |
| Utility/ | OperationGuard and checked handle dereference |

Test-only Position, Velocity, Acceleration and motion systems live under `tests/ECS/Fixtures`. Benchmark types live under `benchmarks/ECS`. Neither belongs to the engine's public component vocabulary.

Read [[ECS Ownership and Lifetimes]] before retaining component references. Use [[ECS Verification]] and [[ECS Benchmarks]] to validate changes. Return to [[Home]].

## Source

- [core/src/ECS/Registry.h](https://github.com/jeryllah0815/JGameEngine/blob/824db8f461624149f05616e488c13f7c1dcd1824/core/src/ECS/Registry.h)
- [core/src/ECS/ComponentType.cpp](https://github.com/jeryllah0815/JGameEngine/blob/824db8f461624149f05616e488c13f7c1dcd1824/core/src/ECS/ComponentType.cpp)
