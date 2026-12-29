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

# ComponentStorage

`ComponentStorage<T>` implements [[Registry]] pools with three vectors. Dense entities and dense components share an index. The sparse vector maps an entity slot index to a candidate dense index. Lookup verifies bounds and compares the full entity, including generation.

```mermaid
flowchart LR
    E[Entity index and generation] --> S[Flat sparse index vector]
    S --> D[Candidate dense row]
    D --> V[Compare full stored Entity]
    V --> C[Component at matching dense row]
    R[Remove middle row] --> M[Move last component into removed row]
    M --> P[Repair moved entity sparse index]
    P --> B[Pop both dense arrays]
```

Get, Has and Remove use constant-time indexed lookup. Remove uses swap-pop, so iteration order can change. Insertion may grow the vectors. Borrowed pointers and references may be invalidated by growth or removal.

Emplace appends the entity before constructing the component and rolls the entity append back if construction throws. The sparse mapping is published after successful construction. Capacity growth can remain after failure. Nothrow component moves keep relocation and swap-pop from throwing.

StorageMemoryUsage reports vector sizes, capacities, used bytes, reserved bytes and utilization. It excludes vector objects, allocator bookkeeping, heap allocations owned by components, registry slots and edit-context allocations. Empty component structs currently occupy dense storage. Sparse indices are flat and retain their high-water allocation after removal. Paging and tag-specialized storage remain possible future optimizations supported by [[ECS Benchmarks]].

Direct storage use has no iteration or reentrancy guard. This is deferred Fix 4. Normal engine access should go through [[Registry]] and its guarded query and mutation APIs.

See [[ECS Ownership and Lifetimes]] and [[ECS Verification]].

## Source

- [core/src/ECS/Storage/ComponentStorage.h](https://github.com/jeryllah0815/JGameEngine/blob/824db8f461624149f05616e488c13f7c1dcd1824/core/src/ECS/Storage/ComponentStorage.h)
- [core/src/ECS/Storage/IComponentStorage.h](https://github.com/jeryllah0815/JGameEngine/blob/824db8f461624149f05616e488c13f7c1dcd1824/core/src/ECS/Storage/IComponentStorage.h)
- [core/src/ECS/Storage/StorageMemoryUsage.h](https://github.com/jeryllah0815/JGameEngine/blob/824db8f461624149f05616e488c13f7c1dcd1824/core/src/ECS/Storage/StorageMemoryUsage.h)
