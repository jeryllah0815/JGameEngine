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

# ECS Benchmarks

**Proposed measurement plan.** Start with slot reuse in [[Entity Lifetime]]. Introduce further cases as each part of [[Hybrid ECS]] works. No ECS timings have been measured yet.

## Keep the comparison fair

```mermaid
flowchart TD
    Make[Generate a fixed workload] --> Ref[Compute reference output]
    Make --> Candidate[Run candidate on identical input]
    Ref --> Match{Same handles and values?}
    Candidate --> Match
    Match -->|No| Fix[Fix correctness before timing]
    Match -->|Yes| Warm[Warm up and measure batches]
    Warm --> Report[Report time, memory and workload]
```

Use a small standalone C++20 executable so window focus, swapchain waits and frame pacing cannot change the result. Run correctness checks with assertions enabled. For timing, use an optimized Release build with both profiling options disabled. Record compiler, optimization flags, CPU, OS and revision. Confirm optimization in the compile command.

## Cases to add as the code lands

| Step | Workload | What to compare or verify |
| --- | --- | --- |
| 1A | Create N live handles, destroy every other one, refill and repeat | Time append, destruction and reuse separately. Slot count should stabilize after warm-up. Old handles must fail validation |
| 1B | Toggle a sparse component on a fixed set of live entities | Track add/remove cost, memory retained after removal and moved-entry correctness |
| 1C | Update all transforms, then swap-remove a middle row | Compare throughput with a flat array of the same data. Verify the moved entity’s location |
| 1D | Read highlighted meshes from dense rows and from a sparse candidate list | Verify equal full handles and values. Compare time per query and rows inspected |
| 1E | Propagate transforms in a shallow tree and a long chain | Compare full updates and single-branch changes against independently computed world matrices |
| 1F | Extract draw commands with shared resources | Count output commands and allocations after capacity stabilizes. Time extraction separately from GPU submission |

For 1D, start with 1,000, 10,000 and 100,000 eligible entities. Try 0%, 0.1%, 1%, 10%, 50% and 100% membership. Compare contiguous and randomly distributed matches. Change membership in a separate pass, swapping equal numbers in and out to hold density constant. Keep the random seed and operation stream identical between implementations. Record mutation time separately from query time.

## Recording a sample

- Check results outside the timed region. For mixed queries compare sorted full handles and corresponding values. Consume a checksum after timing so the compiler cannot discard the work.
- Report first allocation separately. Warm up fixed-capacity batches, then time at least 100 equal batches with `std::chrono::steady_clock`. Alternate strategy order. Report the median and p95 per batch with the operation count. Repeat a noisy run.
- Estimate storage from the capacities of slots, free indices, per-pool indices, handles and component columns. Report used and reserved bytes separately, plus reserved bytes per live entity when the count is nonzero. State which allocator overheads are excluded.
- For an editor trace, enable [[CPU Profiling]] in a separate run. Put one `ENGINE_PROFILE_SCOPE` around a complete system or extraction pass. Per-entity scopes can dominate short operations and fill the recorder.

## Run record

| Revision and build | Case and seed | Live count, density, churn | Operations per batch | Median / p95 | Used / reserved bytes | Correctness |
| --- | --- | --- | --- | --- | --- | --- |
| Pending | 1A reuse | — | — | — | — | — |

Use these measurements to decide whether to add query caches, dirty propagation in [[Scene Graph]] or a different allocation policy. The crossover can change with the workload and hardware.

## Existing integration points

- [core/src/Debug/Profiler.h](https://github.com/jeryllah0815/JGameEngine/blob/d44530d69ce4ed846cde545cb7c73d968c7edb1f/core/src/Debug/Profiler.h)
- [core/CMakeLists.txt](https://github.com/jeryllah0815/JGameEngine/blob/d44530d69ce4ed846cde545cb7c73d968c7edb1f/core/CMakeLists.txt)
- [editor/src/DemoScene.cpp](https://github.com/jeryllah0815/JGameEngine/blob/d44530d69ce4ed846cde545cb7c73d968c7edb1f/editor/src/DemoScene.cpp)
