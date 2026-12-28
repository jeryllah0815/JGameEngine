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

# Scene Graph

This remains planned. The implemented [[ECS System]] currently provides sparse storage and queries. Scene ownership, hierarchy editing and transform propagation are not integrated with the editor yet. See [[Hybrid ECS]] for the current sequence.

**1E · Proposed transform hierarchy for [[Hybrid ECS]].** The graph answers “whose movement should this object inherit?” The component tables answer “which objects should this system process?” Moving an object under a different parent should leave its mesh and material alone.

## One parent, two horses

Start with an identity group transform. Each horse uses its current [[DemoScene]] model matrix as its local transform. This preserves today’s image. Then translate the group by +3 on X.

```mermaid
flowchart TB
    G["Group · world X = 3"] --> A["Horse A · local X = −2"]
    G --> B["Horse B · local X = 1"]
    A --> WA["World X = 1"]
    B --> WB["World X = 4"]
    WA --> D["Extract two draw commands"]
    WB --> D
```

The numbers describe the translation of each placement, before applying the horse’s mesh-centering offset. Test with identity rotation, scale and centering first. Add a rotated parent to catch reversed multiplication order. See [[Math and Coordinates]].

## Data and update order

1. **Store the relationship once.** Each transform has at most one parent, identified by a full handle from [[Entity Lifetime]]. Keep the parent link separate from the dense table signature. Null means root. Any child lists and traversal order are derived data.
2. **Apply edits together.** Between system iterations validate each queued change against previously accepted changes. Require live handles with transforms in the same world. Reject self-parenting and any proposed parent whose ancestor chain contains the child. A rejected edit leaves the existing hierarchy intact.
3. **Rebuild traversal when topology changes.** Include each transform exactly once, parents before children. Cache handles instead of addresses into movable columns. Adding or removing a transform counts as a topology change.
4. **Propagate.** For a root, `world = local`. For a child, `world = parentWorld * local`. Start with a full linear pass every update. If profiling justifies skipping work, a changed ancestor must invalidate its descendants too.
5. **Extract.** After propagation, gather rows with a world transform and a mesh renderer. Populate a reusable array of [[DrawCommand]] records, then hand its span to the renderer. Keep resource ownership in the scene for the first pass. See [[Resource Ownership]].

## First editing policy

Preserve the local matrix when reparenting. Destroying a parent makes each direct child a root and keeps its local matrix. Descendants remain attached to their surviving parents. This can change world positions. A later editor operation could explicitly preserve world transforms if the new parent transform is invertible.

The Hierarchy can enumerate roots and children from the traversal data. Inspector should hold a world context and a selected handle. Validate the handle before reading components and clear stale selection after destruction or scene replacement.

## Acceptance checks

- Translating the group moves both horses. Translating one child leaves its sibling unchanged.
- Parenting the group to a horse fails. Detaching that horse succeeds and changes only its subtree.
- Removing the parent keeps both horses alive. Reusing its index never reattaches them.
- Moving a dense row leaves the parent relationship intact. Both draws still refer to their original materials.

Compare chain depth and fan-out in [[ECS Benchmarks]].

## Existing integration points

- [editor/src/DemoScene.cpp](https://github.com/jeryllah0815/JGameEngine/blob/d44530d69ce4ed846cde545cb7c73d968c7edb1f/editor/src/DemoScene.cpp)
- [editor/src/Panels/HierarchyPanel.cpp](https://github.com/jeryllah0815/JGameEngine/blob/d44530d69ce4ed846cde545cb7c73d968c7edb1f/editor/src/Panels/HierarchyPanel.cpp)
- [editor/src/Panels/InspectorPanel.cpp](https://github.com/jeryllah0815/JGameEngine/blob/d44530d69ce4ed846cde545cb7c73d968c7edb1f/editor/src/Panels/InspectorPanel.cpp)
- [core/src/Graphics/DrawCommand.h](https://github.com/jeryllah0815/JGameEngine/blob/d44530d69ce4ed846cde545cb7c73d968c7edb1f/core/src/Graphics/DrawCommand.h)
- [core/src/Math/MatrixFunctions.h](https://github.com/jeryllah0815/JGameEngine/blob/d44530d69ce4ed846cde545cb7c73d968c7edb1f/core/src/Math/MatrixFunctions.h)
