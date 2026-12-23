---
type: roadmap
status: planned
subsystem: ecs
source_commit: d44530d69ce4ed846cde545cb7c73d968c7edb1f
tags:
  - jgameengine
  - roadmap
  - ecs
  - diagram
---

# Entity Lifetime

**1A · Proposed first implementation.** The first bug to prevent is an Inspector silently switching to a different entity after deletion. A row can move and a slot can be reused. Store the slot index and its generation together.

## 1A.1 · Define a handle

Suggested file `core/src/ECS/Entity.h`. This is a self-contained C++20 example.

```cpp
#pragma once

#include <cstdint>

namespace Core::ECS
{
    struct Entity
    {
        std::uint32_t Index = 0;
        std::uint32_t Generation = 0;

        constexpr bool operator==(const Entity&) const = default;
    };
}
```

Reserve index 0 and generation 0. `Entity{}` is the null handle. Real handles begin at `{1, 1}`. The proposed eight-byte value is cheap to copy. A defaulted equality comparison checks both fields. Only the issuing world can tell whether a handle is alive.

A handle is local to one world. Two worlds can produce identical numbers. Store the world context alongside editor selection, clear it when switching scenes, and use a separate persistent identifier if serialization is introduced.

## Check the header immediately

Put this in a temporary translation unit that can include `ECS/Entity.h`. Include the header first to catch accidental dependencies on the engine precompiled header.

```cpp
#include "ECS/Entity.h"
#include <type_traits>

using Core::ECS::Entity;

static_assert(sizeof(Entity) == 8);
static_assert(std::is_trivially_copyable_v<Entity>);
static_assert(Entity{} == Entity{0, 0});
static_assert(Entity{1, 1} == Entity{1, 1});
static_assert(Entity{1, 1} != Entity{2, 1});
static_assert(Entity{1, 1} != Entity{1, 2});
```

For example, save the checks as `EntityChecks.cpp` at the repository root. From a Visual Studio developer shell run `cl /nologo /std:c++20 /Zs /Icore/src EntityChecks.cpp`. On Linux use `c++ -std=c++20 -Icore/src -fsyntax-only EntityChecks.cpp`. A successful compile confirms the layout and comparison contract. A normal editor build may skip an unreferenced header.

## 1A.2 · Make the world responsible for lifetime

Give `Core::ECS::World` three public operations.

```cpp
Entity CreateEntity();
bool DestroyEntity(Entity entity);
bool IsAlive(Entity entity) const;
```

Start with a slot vector containing a reserved element at index 0 and a stack of free indices. A slot stores a generation and whether it is alive. The slot index stays stable across vector growth. Keep indices in the free list so no pointer can dangle after reallocation.

```mermaid
flowchart TD
    Fresh[Append slot 1 at generation 1] --> Live["Create horse A with handle 1,1"]
    Live --> Delete[Destroy A and invalidate the slot]
    Delete --> Free[Increment to generation 2 and recycle]
    Free --> New["Create horse B with handle 1,2"]
    New --> Old{"Check old selection 1,1"}
    Old -->|Generation differs| Clear[Reject A and clear selection]
    New --> Current{"Check new handle 1,2"}
    Current -->|Live and equal| Read[Read horse B]
```

- **Create.** Reuse a free slot first, otherwise append a slot at generation 1. Mark it live and return its current pair. Guard index exhaustion before narrowing the vector size.
- **Validate.** Reject index zero and out-of-range indices before indexing the vector. Require a live slot with equal generation.
- **Destroy.** Reject invalid handles without changing the free list. Mark the slot dead and increment its generation once before recycling. Retire a slot at the maximum generation to prevent wraparound. When components arrive, detach their data and relationships before making the slot reusable.

For methods defined out of line in `core_lib` and called from the editor, follow the existing `CORE_API` export convention. The value-only header above needs no exported functions.

## 1A.3 · Prove reuse is safe

Run this sequence in a fresh world.

| Operation | Expected result |
| --- | --- |
| Check `{}` and an out-of-bounds handle | Both return false |
| Create A and B | Both are live and distinct |
| Destroy A twice | First succeeds, second fails. B stays live |
| Create C | C reuses A’s index, carries a different generation and is live |
| Try to destroy A again | Fails. C stays live |
| Create D | D has a different live index from B and C. This catches duplicate free-list entries |
| Force several slot-vector reallocations | B and C still validate |

The only deliverable for 1A is a tested lifetime model. [[Hybrid ECS]] adds row locations later. [[Scene Graph]] and editor selection can use the same handle. See [[ECS Benchmarks]] for the first measurements.

## Existing integration points

- [editor/src/Panels/HierarchyPanel.cpp](https://github.com/jeryllah0815/JGameEngine/blob/d44530d69ce4ed846cde545cb7c73d968c7edb1f/editor/src/Panels/HierarchyPanel.cpp)
- [editor/src/Panels/InspectorPanel.cpp](https://github.com/jeryllah0815/JGameEngine/blob/d44530d69ce4ed846cde545cb7c73d968c7edb1f/editor/src/Panels/InspectorPanel.cpp)
- [core/src/Core/Export.h](https://github.com/jeryllah0815/JGameEngine/blob/d44530d69ce4ed846cde545cb7c73d968c7edb1f/core/src/Core/Export.h)
- [core/CMakeLists.txt](https://github.com/jeryllah0815/JGameEngine/blob/d44530d69ce4ed846cde545cb7c73d968c7edb1f/core/CMakeLists.txt)
