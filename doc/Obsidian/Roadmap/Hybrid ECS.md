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

# Hybrid ECS

**Steps 1A–1F · Design proposal.** Reproduce the two horses from [[DemoScene]] using entity data. Keep the renderer’s existing [[DrawCommand]] input. Start with [[Entity Lifetime]] before allocating component storage.

## A working example

Today the editor owns one mesh, two materials and two draw commands. The constructor loads assets once. `DemoScene::Update` writes two model matrices. The Hierarchy displays a fixed label and Inspector displays “No selection”.

For the first ECS scene, create two entities that refer to the same mesh and different materials. Change one transform without affecting the other. Highlighting one horse should leave both in the same dense table. Deleting a selected horse should clear the Inspector even if a new entity immediately takes its slot.

## Where the data lives

An entity is an identity. A component holds data. A system processes the set of entities that have the data it needs. In this proposal, storage is chosen per component type. A single entity can use both storage paths.

```mermaid
classDiagram
    direction TB
    class Entity {
        +uint32 Index
        +uint32 Generation
    }
    class World {
        +CreateEntity() Entity
        +DestroyEntity(Entity) bool
        +IsAlive(Entity) bool
    }
    World --> Entity : validates
    World *-- SlotTable
    World *-- ArchetypeTable
    World *-- SparsePool
    SlotTable ..> ArchetypeTable : table and row
    SparsePool ..> Entity : full handles
    SceneGraph ..> Entity : parent links
    SceneGraph ..> World : updates transforms
    RenderExtraction ..> World : reads components
    RenderExtraction --> DrawCommand : produces
```

| Structure | Stores | First invariant to test |
| --- | --- | --- |
| World slot table | Generation and live state, later a table and row location | A stale handle never resolves to a replacement entity |
| Archetype tables | Packed columns for stable combinations such as `LocalTransform`, `WorldTransform` and `MeshRenderer` | Columns and the entity array share a row index. A swap removal repairs the moved entity’s location |
| Independent sparse pools | Optional or frequently changed data such as `Highlight` | Adding or removing a sparse component leaves the dense table and row unchanged |
| [[Scene Graph]] | Parent relationships and a traversal order | Ancestors update before descendants. Storage order can change independently |
| Render extraction | A reusable contiguous list of draw commands | Mesh and material owners outlive GPU use. Commands carry a copy of the world matrix |

## How a mixed query finds the right data

Suppose 100,000 entities have transforms and 100 are highlighted. The component types stored in dense columns determine each table’s signature. Sparse membership does not split that table.

1. **Draw every mesh.** Visit matching tables and scan `WorldTransform` and `MeshRenderer` in row order. Skip sparse lookups entirely.
2. **Draw highlighted meshes.** Start with the packed handles in the highlight pool. Validate the full handle, resolve its table and row, then check for both dense columns. Read the matching rows.
3. **Try a dense scan as a baseline.** Scan the eligible rows and test highlight membership. This can win when most rows match or sparse lookups scatter reads. Compare both strategies in [[ECS Benchmarks]] before choosing a crossover.

For a sparse lookup, use the handle’s index to find a candidate packed position. Check bounds and compare the full stored handle including the generation. On swap removal, repair the moved handle’s sparse entry. A dense migration also updates the world slot that points to the moved row.

## Implementation order

| Step | Deliverable | Evidence |
| --- | --- | --- |
| 1A | World-local entity handle and create/destroy/validate operations | Pass the stale-handle test in [[Entity Lifetime]] without SDL or Vulkan |
| 1B | One packed sparse pool | Add, replace, swap-remove and reuse an index safely |
| 1C | Dense columns and entity locations | Remove a middle row and find the moved entity again |
| 1D | Mixed queries | Both traversal orders return the same full handles and component values |
| 1E | Parent links and transforms | Move one parent, reject a cycle and validate world matrices |
| 1F | Scene extraction and editor selection | Render both horses and inspect either one by handle |

Keep the first version single-threaded. Apply structural edits between iterations. Avoid retaining row pointers or component references across an edit that can move storage. Measure each step as it lands. Chunking, query caches and parallel scheduling remain open until a workload justifies them.

Return to [[Home]] or [[Rendering Roadmap]].

## Existing integration points

- [editor/src/DemoScene.cpp](https://github.com/jeryllah0815/JGameEngine/blob/d44530d69ce4ed846cde545cb7c73d968c7edb1f/editor/src/DemoScene.cpp)
- [core/src/Graphics/DrawCommand.h](https://github.com/jeryllah0815/JGameEngine/blob/d44530d69ce4ed846cde545cb7c73d968c7edb1f/core/src/Graphics/DrawCommand.h)
- [editor/src/Editor.cpp](https://github.com/jeryllah0815/JGameEngine/blob/d44530d69ce4ed846cde545cb7c73d968c7edb1f/editor/src/Editor.cpp)
- [editor/src/Panels/HierarchyPanel.cpp](https://github.com/jeryllah0815/JGameEngine/blob/d44530d69ce4ed846cde545cb7c73d968c7edb1f/editor/src/Panels/HierarchyPanel.cpp)
- [editor/src/Panels/InspectorPanel.cpp](https://github.com/jeryllah0815/JGameEngine/blob/d44530d69ce4ed846cde545cb7c73d968c7edb1f/editor/src/Panels/InspectorPanel.cpp)
