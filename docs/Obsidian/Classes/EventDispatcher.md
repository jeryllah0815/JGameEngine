---
type: class
status: implemented
subsystem: events
source_commit: e66743dfb552497bbb4e1f706721a7772c691171
tags:
  - class
  - events
---

# EventDispatcher

`Core::EventDispatcher` stores callbacks by `EventType` and dispatches an [[Events|Event]] synchronously. [[Application]] owns the dispatcher.

## Public interface

- `Subscribe(type, callback)` returns a monotonically assigned `ListenerID`.
- `Unsubscribe(type, id)` deactivates and removes the matching listener.
- `Dispatch(Event&)` invokes active listeners in subscription order until `event.handled` is true.

The registry maps event types to vectors of `Shared<Listener>` from [[Core Types]]. A listener contains its ID, callback, and active flag.

## Mutation and recursive dispatch

Dispatch takes a **snapshot of shared listener records**, not copies of their callbacks. This establishes the following behavior:

| Change during a callback | Effect |
|---|---|
| Subscribe a new listener | It does not run in the current snapshot. |
| Unsubscribe a later listener | Its shared record becomes inactive, so the current snapshot skips it. |
| Unsubscribe the running listener | Its record stays alive until the snapshot releases it. |
| Dispatch recursively | The nested dispatch takes a new snapshot of the updated registry. |
| Set `event.handled = true` | Remaining listeners in that dispatch are skipped. |

Events are borrowed for the duration of the synchronous call. Callbacks should copy data they need to retain instead of retaining references to application-created stack events. There are no locks or deferred queues; cross-thread dispatch is not provided.

See [[Event System]] for SDL-to-engine translation.

## Source

- `core/src/Events/EventDispatcher.h` — [source](https://github.com/jeryllah0815/JGameEngine/blob/e66743dfb552497bbb4e1f706721a7772c691171/core/src/Events/EventDispatcher.h)
- `core/src/Events/EventDispatcher.cpp` — [source](https://github.com/jeryllah0815/JGameEngine/blob/e66743dfb552497bbb4e1f706721a7772c691171/core/src/Events/EventDispatcher.cpp)
