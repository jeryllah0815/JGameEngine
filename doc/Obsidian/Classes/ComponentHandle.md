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

# ComponentHandle

`ComponentHandle<T>` weakly references an internal typed EditEntry owned by [[EditContext]]. The entry resolves a pending [[DeferredComponent]] or looks up the committed component by entity in [[Registry]] each time. Committed storage may move without making the handle retain an old address.

Get returns a borrowed pointer or nullptr. IsValid resolves the current value. Dereference uses the same checked helper as DeferredComponent. Handles expire when the entry is removed, their entity is queued for destruction, the context is destroyed or playback is accepted. Rejected playback during registry iteration preserves them.

The registry must outlive the context and all valid handles. A returned raw pointer has no such relocation protection and must not be retained across structural changes. Weak ownership does not make concurrent ECS access supported.

Component-instance identity is not tracked. Direct removal and re-addition through Registry, or edits through another context, can make a handle resolve a replacement component on the same live entity. Use a single EditContext per phase until a stronger identity mechanism is introduced. Entity generations continue to protect against entity-slot reuse.

See [[ECS Ownership and Lifetimes]] and [[Entity Lifetime]].

## Source

- [core/src/ECS/Editing/ComponentHandle.h](https://github.com/jeryllah0815/JGameEngine/blob/824db8f461624149f05616e488c13f7c1dcd1824/core/src/ECS/Editing/ComponentHandle.h)
- [core/src/ECS/Detail/EditEntry.h](https://github.com/jeryllah0815/JGameEngine/blob/824db8f461624149f05616e488c13f7c1dcd1824/core/src/ECS/Detail/EditEntry.h)
