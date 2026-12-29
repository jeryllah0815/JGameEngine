---
type: architecture
status: implemented
subsystem: ecs
source_commit: 824db8f461624149f05616e488c13f7c1dcd1824
tags:
  - jgameengine
  - ecs
  - architecture
---

# ECS Ownership and Lifetimes

Read [[ECS System]] for the public API routes. The registry owns committed state, while command buffers and edit contexts borrow it. These owners are noncopyable and nonmovable. Component handles are copyable weak observers.

```mermaid
classDiagram
    Registry *-- ComponentStorage : owns typed pools
    Registry ..> Entity : validates slot and generation
    EntityCommandBuffer --> Registry : borrows
    EntityCommandBuffer *-- PendingPayload : owns queued values
    DeferredComponent ..> PendingPayload : weak access
    EditContext --> Registry : borrows
    EditContext *-- EntityCommandBuffer : private commands
    EditContext *-- EditEntry : grouped tracking entries
    ComponentHandle ..> EditEntry : weak access
    EditEntry --> Registry : resolves committed value
    EditEntry --> DeferredComponent : resolves pending value
```

The component pools are dense vectors, so insertion growth and swap-pop can invalidate raw references. Query callbacks receive borrowed references. Apply structural edits between query passes or record them with [[EntityCommandBuffer]]. A [[ComponentHandle]] resolves its value again on access, while a cached pointer returned by Get remains borrowed.

```mermaid
sequenceDiagram
    participant User
    participant Context as EditContext
    participant Buffer as EntityCommandBuffer
    participant Payload as Queued component
    User->>Context: Destroy context without playback
    Context->>Context: Set m_IsBusy true
    Context->>Buffer: Destroy last-declared member first
    Buffer->>Buffer: Reject recursive recording and playback
    Buffer->>Payload: Destroy queued payload
    Payload->>Context: HasComponent while tracking containers live
    Context-->>Payload: Context visibility result
    Context->>Context: Destroy tracking entries and destroyed set
```

## Boundaries and deferred work

- Registry operations are single-threaded. Component type registration synchronization does not change that contract.
- Direct ComponentStorage use lacks structural iteration and callback guards. Deferred Fix 4 remains open.
- DestroyEntity may allocate when pushing a recycled index onto m_FreeIndices. Allocation failure can leave destruction partially completed. Deferred Fix 6 remains open.
- Context handles do not track component-instance identity when structural changes bypass that context.
- Command playback has partial-application exception semantics and provides no rollback transaction.
- Entity values identify a slot within one registry. Cross-registry references and saved identifiers need an explicit higher-level design.

See [[Registry]], [[ComponentStorage]], [[EditContext]], [[ECS Verification]] and [[Hybrid ECS]].
