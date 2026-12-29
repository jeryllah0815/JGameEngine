---
type: class
status: implemented
subsystem: ecs
source_commit: 824db8f461624149f05616e488c13f7c1dcd1824
tags:
  - jgameengine
  - ecs
  - class
---

# Registry

`Core::ECS::Registry` owns live entity slots, a free-index stack and component pools indexed by ComponentTypeID. It is neither copyable nor movable because contexts and internal component callbacks can borrow its address.

`CreateEntity()` returns an eight-byte [[Entity Lifetime|Entity]]. `DestroyEntity()` removes all components and advances the generation. A slot at the maximum generation is retired. `IsAlive()` validates bounds, live state and generation.

| Component operation | Contract |
| --- | --- |
| AddComponent / EmplaceComponent | Return a pointer on insertion, nullptr for duplicate or rejected insertion |
| GetComponent | Borrowed pointer, nullptr when absent or mutation is active |
| HasComponent | Presence check, false during mutation |
| RemoveComponent | True when a matching component was removed |
| ForEach | Visits the intersection, preserving requested argument order |

The explicit object parameter in GetComponent and ForEach preserves const access. A const registry yields const references. A mutable registry supports a mixture such as `ForEach<Position, const Velocity>`. Component types must be unique within a query.

A single-component query scans its pool directly. A multi-component query selects the smallest available pool, traverses its dense components, and resolves the remaining types by entity. Missing or empty pools produce no callbacks. There is no retained query cache or iterator API yet.

Nested queries are permitted. Structural mutation and playback are rejected while any query is active. Iteration depth is released on exceptions. An operation guard also rejects recursive structural changes from component constructors, moves and destructors. Registry destruction clears pools while the mutation guard is active.

ComponentType IDs are registered centrally in ComponentType.cpp, with a cached ID per plain type. Registration uses a mutex. Registry operations themselves remain single-threaded. IDs are runtime implementation details and must not be serialized.

See [[ComponentStorage]], [[EntityCommandBuffer]], [[EditContext]] and [[ECS Ownership and Lifetimes]].

## Source

- [core/src/ECS/Registry.h](https://github.com/jeryllah0815/JGameEngine/blob/824db8f461624149f05616e488c13f7c1dcd1824/core/src/ECS/Registry.h)
- [core/src/ECS/ComponentType.h](https://github.com/jeryllah0815/JGameEngine/blob/824db8f461624149f05616e488c13f7c1dcd1824/core/src/ECS/ComponentType.h)
- [core/src/ECS/ComponentType.cpp](https://github.com/jeryllah0815/JGameEngine/blob/824db8f461624149f05616e488c13f7c1dcd1824/core/src/ECS/ComponentType.cpp)
