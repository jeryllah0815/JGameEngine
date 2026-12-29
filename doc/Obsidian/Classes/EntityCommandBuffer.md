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

# EntityCommandBuffer

`EntityCommandBuffer` borrows a [[Registry]] and owns an ordered vector of move-only command functions. The registry must outlive it. The buffer is neither copyable nor movable.

DestroyEntity, RemoveComponent and CreateEntity record operations. AddComponent returns a [[DeferredComponent]] for a separately owned pending value. Input values are captured by value, so editing a pending payload does not modify the caller's original object.

Playback swaps pending commands into an active batch, executes them in recording order, then clears that batch. Its result counts successful commands. CreateEntity with several components counts as one command. Duplicate or stale operations may fail individually without aborting the batch. A partially constructed deferred entity is destroyed when component insertion fails.

Recording from inside recording is rejected. Recursive playback is rejected. Recording during playback is permitted and goes into the next pending batch. Playback during registry iteration or mutation returns zero and preserves pending commands. Reserve grows both vectors while idle and preserves pending payload addresses.

Playback is not transactional. If an executing command throws, already applied changes remain, the rest of the active batch is discarded, and commands recorded for the next batch remain pending. Component destructors must follow the normal C++ nonthrowing destructor contract.

On destruction the buffer enables its recording and playback guards before clearing queued payloads. See [[ECS Ownership and Lifetimes]] for the containing EditContext destruction order. Use [[EditContext]] when pending membership must be queried immediately.

## Source

- [core/src/ECS/Commands/EntityCommandBuffer.h](https://github.com/jeryllah0815/JGameEngine/blob/824db8f461624149f05616e488c13f7c1dcd1824/core/src/ECS/Commands/EntityCommandBuffer.h)
