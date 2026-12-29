---
type: roadmap
status: planned
subsystem: ecs
source_commit: 824db8f461624149f05616e488c13f7c1dcd1824
tags:
  - jgameengine
  - ecs
  - roadmap
---

# Hybrid ECS

The implemented foundation is [[ECS System]], using [[Registry]] and independent sparse-set pools. Archetype tables and mixed sparse/archetype queries remain planned. The editor still uses [[DemoScene]].

The intended hybrid lets stable component combinations occupy packed table columns and keeps optional or frequently changed components in independent sparse pools. Sparse membership should not force table migration. Benchmarks will determine whether this design improves the target workloads.

```mermaid
flowchart TD
    Current[Implemented Registry and sparse-set queries] --> Scene[Planned scene integration and render extraction]
    Scene --> Graph[Planned scene graph and transform propagation]
    Graph --> Review[Design and benchmark checkpoint]
    Review --> Tables[Planned archetype tables and migrations]
    Tables --> Mixed[Planned mixed table and sparse queries]
    Mixed --> Schedule[Future scheduling and parallel execution]
```

## Implementation sequence

| Stage | State |
| --- | --- |
| Entities, generations, sparse pools and guarded queries | Implemented |
| Command buffer, immediate deferred edits and handles | Implemented |
| Audit fixes, source cleanup, tests, benchmarks and standalone CMake | Implemented through 9I, with documented verification gaps |
| Obsidian milestone documentation | This update |
| Scene ownership, entity wrapper and render extraction | Upcoming design and tutorials |
| Parent-child hierarchy and local/world transforms | Planned in [[Scene Graph]] |
| Review hybrid architecture and external references before archetypes | Planned checkpoint |
| Archetype storage, migration and mixed queries | Future implementation |
| Scheduling, parallelism and persistent serialization | Future work |

The public entity wrapper can eventually offer familiar AddComponent and GetComponent calls while selecting the appropriate access phase internally. It is not implemented yet. Preserve the distinction between committed storage and the editing view described in [[EditContext]].

For highlighted-mesh queries, compare a sparse-driven lookup against a table scan once tables exist. Stable combinations may benefit from cached table matching. Highly variable membership may favor independent sparse pools. No universal crossover or performance superiority has been established.

Track measurements in [[ECS Benchmarks]]. Retain the deferred correctness limits in [[ECS Ownership and Lifetimes]]. Return to [[Home]].
