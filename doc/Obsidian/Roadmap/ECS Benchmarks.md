---
type: reference
status: implemented
subsystem: ecs
source_commit: 824db8f461624149f05616e488c13f7c1dcd1824
tags:
  - jgameengine
  - ecs
  - reference
---

# ECS Benchmarks

`JGameECSBenchmarks` is a standalone C++23 executable that runs independently of SDL, Vulkan and the editor. [[Build and Dependencies]] documents its CMake switches. [[ECS Verification]] records the checked configurations.

The implementation uses ten warm-up iterations and one hundred timing samples. It reports microsecond medians and nearest-rank p95 values. Correctness checks remain active in Release. Match counts, component values, membership and checksums are validated outside measured sections where practical. Tests of general statistics handling cover odd, even and empty samples in the 9I review tooling.

```mermaid
flowchart LR
    Build[Release build and marker check] --> Warm[Ten warm-up iterations]
    Warm --> Sample[One hundred samples]
    Sample --> Verify[Validate values, membership and checksums]
    Verify --> Stats[Median and p95 microseconds]
    Stats --> Save[Three UTF-8 captures with progress output]
    Save --> Compare[Compare matching workload and build metadata]
```

| Source | Cases |
| --- | --- |
| StorageBenchmarks.cpp | Fresh insertion, lookup hits/misses, half removal, refill, sparse capacity and rare components |
| QueryBenchmarks.cpp | Position and Velocity intersections at 1%, 10% and 100% membership |
| RegistryBenchmarks.cpp | Direct storage, registry and unordered_map lookup |
| EditContextBenchmarks.cpp | Recording, pending and committed reads, presence, cached handles, reservation and grouped destruction |
| BenchmarkUtilities.h | Warm-up/sample constants, active Require checks and timing statistics |

Query workloads use 1,000, 10,000 and 100,000 entities. Editing workloads include 100, 1,000 and 10,000 entities with and without reservation. Grouped destruction uses 1,000, 4,000 and 8,000 entities. The current benchmark does not establish archetype performance, broad multi-type scaling or full scene performance.

```powershell
cmake -S . -B build-ecs-release -DJGE_BUILD_ENGINE=OFF -DBUILD_TESTING=ON -DJGE_BUILD_ECS_BENCHMARKS=ON -DCMAKE_BUILD_TYPE=Release
cmake --build build-ecs-release --config Release
.\benchmarks\benchmark.ps1 -Label "milestone" -ExecutablePath ".\build-ecs-release\bin\JGameECSBenchmarks.exe"
```

The script verifies `--build-info`, captures three runs under `benchmarks/ECS/Results/<label>/`, writes UTF-8 without a BOM and prints running output. Debug executables fail the marker check. Build type is encoded by CMake and checked alongside NDEBUG. Confirm actual optimization flags separately.

Historical results are preserved. The old Fix8 captures have assertions enabled despite their Release filenames and must not be used as optimized Release evidence. Fix8Complete and 9H captures report assertions disabled. Compiler, allocator, CPU, operating system and background load affect results. Capture these separately because the current output does not include full machine metadata. Timing comparisons should use the same machine, flags and workload. Linux and Windows numbers are not directly interchangeable.

A same-environment performance comparison across the entire cleanup remains unreported. Successful benchmark validation does not establish a speedup. Read [[Hybrid ECS]] before extending the workload for tables or scheduling.

## Source

- [benchmarks/ECS/Main.cpp](https://github.com/jeryllah0815/JGameEngine/blob/824db8f461624149f05616e488c13f7c1dcd1824/benchmarks/ECS/Main.cpp)
- [benchmarks/ECS/BenchmarkUtilities.h](https://github.com/jeryllah0815/JGameEngine/blob/824db8f461624149f05616e488c13f7c1dcd1824/benchmarks/ECS/BenchmarkUtilities.h)
- [benchmarks/ECS/QueryBenchmarks.cpp](https://github.com/jeryllah0815/JGameEngine/blob/824db8f461624149f05616e488c13f7c1dcd1824/benchmarks/ECS/QueryBenchmarks.cpp)
- [benchmarks/ECS/EditContextBenchmarks.cpp](https://github.com/jeryllah0815/JGameEngine/blob/824db8f461624149f05616e488c13f7c1dcd1824/benchmarks/ECS/EditContextBenchmarks.cpp)
- [benchmarks/benchmark.ps1](https://github.com/jeryllah0815/JGameEngine/blob/824db8f461624149f05616e488c13f7c1dcd1824/benchmarks/benchmark.ps1)
