---
type: reference
status: verified
subsystem: ecs
source_commit: 824db8f461624149f05616e488c13f7c1dcd1824
tags:
  - jgameengine
  - ecs
  - reference
---

# ECS Verification

The reviewed source is feature/ecs at `824db8f`, including the [[EditContext]] teardown correction. The remote still showed this revision when the documentation update began, so the subsequently reported cosmetic cleanup was not visible.

| Check | Evidence |
| --- | --- |
| Standalone Debug and Release | Full CTest ECS.Registry suite passed on Linux with GCC 14.2 |
| AddressSanitizer and UndefinedBehaviorSanitizer | Expanded suite at 824db8f passed |
| Regression organization | Seven suites, 33 runtime test functions and 36 static assertions |
| Independent headers at 689a9ae | All 23 ECS, fixture and benchmark headers compiled individually with warnings as errors |
| Model comparison at 689a9ae | 200,000 randomized operations and four-pool intersections passed |
| Boundary probes at 689a9ae | Maximum-generation retirement and throwing-constructor rollback passed |
| Engine-enabled Debug at 689a9ae | Core, editor, ECS tests and benchmarks built with pinned dependencies; CTest passed |
| Release capture script at 689a9ae | PowerShell 7 on Linux produced three complete captures and rejected Debug input |

The standalone checks build only ECS, so they do not depend on graphics libraries. The engine-enabled verification used a separate source copy with pinned submodules and local dependency paths. It covered compilation and linking. No editor interaction or rendering was exercised in this 9I pass. Additional probes were review tools outside the repository's committed regression suite.

## Teardown regression

The original context declared its command buffer before tracking containers, causing the containers to be destroyed first. A queued component destructor could then query expired container objects. The new test leaves commands pending, queues entity destruction and asks HasComponent from a payload destructor. It checks that the entity stays hidden during teardown and that no deferred edit was committed. The test failed with the earlier member order and passes after declaring the command buffer last. See [[ECS Ownership and Lifetimes]].

## Remaining checks

Windows MSVC standalone Debug and Release builds, CTest runs, native PowerShell capture, engine-enabled Debug and Release builds, DLL loading and editor interaction remain unverified here. Engine-enabled Release is also outstanding on Linux. Build with a compiler supporting C++23 explicit object parameters. Verify the editor can launch, render, resize, detach panels, minimize, restore and shut down.

```powershell
cmake -S . -B build-ecs -DJGE_BUILD_ENGINE=OFF -DBUILD_TESTING=ON -DJGE_BUILD_ECS_BENCHMARKS=ON
cmake --build build-ecs --config Debug
ctest --test-dir build-ecs -C Debug --output-on-failure
cmake --build build-ecs --config Release
ctest --test-dir build-ecs -C Release --output-on-failure
```

For a single-configuration generator, set CMAKE_BUILD_TYPE and use separate Debug and Release directories. Repeat with JGE_BUILD_ENGINE=ON to check graphics integration. See [[Build and Dependencies]] and [[ECS Benchmarks]].

Deferred Fixes 4 and 6 and the component-instance identity limitation remain explicit in [[ECS Ownership and Lifetimes]]. These results do not assert that every possible lifetime or allocation failure has been covered.

## Source

- [tests/ECS/Main.cpp](https://github.com/jeryllah0815/JGameEngine/blob/824db8f461624149f05616e488c13f7c1dcd1824/tests/ECS/Main.cpp)
- [tests/ECS/EditContextTests.cpp](https://github.com/jeryllah0815/JGameEngine/blob/824db8f461624149f05616e488c13f7c1dcd1824/tests/ECS/EditContextTests.cpp)
- [tests/ECS/RegistryTests.cpp](https://github.com/jeryllah0815/JGameEngine/blob/824db8f461624149f05616e488c13f7c1dcd1824/tests/ECS/RegistryTests.cpp)
- [tests/ECS/QueryTests.cpp](https://github.com/jeryllah0815/JGameEngine/blob/824db8f461624149f05616e488c13f7c1dcd1824/tests/ECS/QueryTests.cpp)
- [tests/ECS/CMakeLists.txt](https://github.com/jeryllah0815/JGameEngine/blob/824db8f461624149f05616e488c13f7c1dcd1824/tests/ECS/CMakeLists.txt)
- [cmake/JGameECS.cmake](https://github.com/jeryllah0815/JGameEngine/blob/824db8f461624149f05616e488c13f7c1dcd1824/cmake/JGameECS.cmake)
