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

# DeferredComponent

`DeferredComponent<T>` is a copyable weak handle to a pending component payload owned by [[EntityCommandBuffer]]. Get returns a borrowed pointer or nullptr. IsValid and explicit bool report whether the payload still exists. Dereference requires validity and uses Utility::RequireComponent, with an assertion and an unconditional abort fallback in Release.

Playback or buffer destruction expires the handle. Successful playback moves the payload value into [[Registry]] storage, which has a separate lifetime and address. Get does not extend the returned pointer's lifetime. The implementation follows the single-threaded ECS contract.

For a handle that also resolves existing committed components through a context, use [[ComponentHandle]].

## Source

- [core/src/ECS/Commands/DeferredComponent.h](https://github.com/jeryllah0815/JGameEngine/blob/824db8f461624149f05616e488c13f7c1dcd1824/core/src/ECS/Commands/DeferredComponent.h)
- [core/src/ECS/Utility/ComponentAccess.h](https://github.com/jeryllah0815/JGameEngine/blob/824db8f461624149f05616e488c13f7c1dcd1824/core/src/ECS/Utility/ComponentAccess.h)
