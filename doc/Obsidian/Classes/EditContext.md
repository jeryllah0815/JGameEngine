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

# EditContext

`EditContext` borrows a [[Registry]], owns a private [[EntityCommandBuffer]], and groups tracking entries by entity in an unordered_multimap. Each entry records a ComponentTypeID and an internal typed EditEntry. A null entry marks a queued removal. A separate entity set hides queued destruction.

AddComponent returns a [[ComponentHandle]] immediately. GetComponent retrieves the same pending value or lazily tracks an existing committed component. HasComponent checks the context's view. Committed values returned through the context are modified immediately. Pending values remain separate until playback. This is an editing overlay, not a snapshot or rollback transaction.

```cpp
Registry registry;
const Entity horse = registry.CreateEntity();
EditContext edits{registry};
auto added = edits.AddComponent<Velocity>(horse);
added->X = 4.0f;
auto same = edits.GetComponent<Velocity>(horse);
same->X += 40.0f;
// added->X is 44. Registry membership is still unchanged.
edits.Playback();
// Temporary handles expired. The committed Velocity now has X == 44.
```

This example uses a user-defined Velocity with an X member. Test fixtures are outside the engine headers.

RemoveComponent expires existing handles to that entry and queues removal. A later addition creates a replacement entry. DestroyEntity hides the entity and erases its grouped entries without scanning unrelated entities. Presence checks avoid copying shared ownership. Reserve accepts command, tracking-entry and destroyed-entity capacities.

Accepted playback clears all entries and destruction markers, even when there are no commands. Rejected playback during iteration preserves handles. Recursive operations modifying tracking state are rejected. Add and remove roll back newly inserted tracking entries if command recording throws.

Member order is part of the lifetime contract. `m_Commands` is declared last and destroyed first, so queued component destructors can still consult live tracking containers. `m_IsBusy` is declared first and remains active through teardown. [[ECS Verification]] covers the regression that leaves commands pending and queries presence from a payload destructor.

Keep one context for an editing phase. Direct structural changes through another context or the registry can bypass handle invalidation. See [[ECS Ownership and Lifetimes]].

## Source

- [core/src/ECS/Editing/EditContext.h](https://github.com/jeryllah0815/JGameEngine/blob/824db8f461624149f05616e488c13f7c1dcd1824/core/src/ECS/Editing/EditContext.h)
- [core/src/ECS/Detail/EditEntry.h](https://github.com/jeryllah0815/JGameEngine/blob/824db8f461624149f05616e488c13f7c1dcd1824/core/src/ECS/Detail/EditEntry.h)
