---
type: concept
status: implemented
subsystem: ecs
source_commit: 824db8f461624149f05616e488c13f7c1dcd1824
tags:
  - jgameengine
  - ecs
  - concept
---

# Entity Lifetime

Entity is an eight-byte value containing a 32-bit Index and a 32-bit Generation. Equality compares both. `Entity{}` is null. [[Registry]] reserves slot zero and creates live slots with generation one.

DestroyEntity removes components, marks the slot dead and advances its generation before recycling its index. A slot already at the maximum generation is retired instead of wrapping back to an earlier identity.

```mermaid
flowchart TD
    Fresh[Append slot with generation one] --> Live[Live Entity index and generation]
    Free[Reuse a free index with its advanced generation] --> Live
    Live --> Destroy[Mark dead and remove components]
    Destroy --> Max{Generation already maximum?}
    Max -->|No| Advance[Advance generation and push free index]
    Advance --> Free
    Max -->|Yes| Retire[Retire slot permanently]
    Stale[Earlier entity value] --> Reject[Bounds, alive and generation validation reject stale access]
```

Indices survive vector relocation because handles contain values rather than slot addresses. A generation detects reuse of the same slot. A component's dense row can change independently during swap-pop, as described in [[ComponentStorage]].

Two registries can issue the same entity value. The caller must keep the registry context. Editor selection should carry its scene context when [[Scene Graph|scene integration]] is added. Persistent serialization identifiers remain future work.

The regression suite checks stale reads and destruction, invalid handles, slot growth and one million generations of reuse. A separate 9I probe forced the final generation and checked retirement. There is no public setter for generations and this boundary probe is outside the committed suite.

Deferred Fix 6 concerns allocation while returning an index to the free list. See [[ECS Ownership and Lifetimes]] and [[ECS Verification]].

## Source

- [core/src/ECS/Entity.h](https://github.com/jeryllah0815/JGameEngine/blob/824db8f461624149f05616e488c13f7c1dcd1824/core/src/ECS/Entity.h)
- [core/src/ECS/Registry.h](https://github.com/jeryllah0815/JGameEngine/blob/824db8f461624149f05616e488c13f7c1dcd1824/core/src/ECS/Registry.h)
- [tests/ECS/EntityTests.cpp](https://github.com/jeryllah0815/JGameEngine/blob/824db8f461624149f05616e488c13f7c1dcd1824/tests/ECS/EntityTests.cpp)
