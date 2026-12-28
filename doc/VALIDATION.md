# Documentation validation

## ECS milestone documentation at 824db8f

The ECS notes describe feature/ecs at `824db8f461624149f05616e488c13f7c1dcd1824`. The reported subsequent cosmetic cleanup was not present on the remote when checked. Older rendering and window notes retain their original pinned revisions and historical runtime evidence.

| Check | Result |
| --- | --- |
| Notes and metadata | 102 notes, no broken note links or orphans |
| Note graph | 840 directed links and 633 unique undirected pairs |
| Navigation | All 102 notes reachable from Home by following outgoing links |
| Diagrams | 35 Mermaid blocks and 35 standalone SVG exports |
| Updated diagrams | Six ECS diagrams rendered with Mermaid in headless Chromium and parsed as XML |
| Canvas | 39 file cards, 42 edges, all cards connected and all file targets present |
| Source references | 378 pinned source links checked against each referenced Git revision |

The ECS report is available as [ECS Verification](<Obsidian/Systems/ECS Verification.md>). It records Linux Debug, Release and sanitizer results for the teardown fix, earlier engine-enabled Debug build results and remaining Windows and engine-enabled Release checks. The 33 runtime test functions and 36 compile-time assertions remain split across seven suites. Documentation validation does not run Obsidian itself or establish native desktop behavior.

Documentation updates add the ECS system overview, owner and handle class notes, sparse storage and teardown diagrams, current build commands, benchmark caveats, deferred-fix footnotes and the revised roadmap. Existing runtime behavior is not changed by this update.


The reviewed engine snapshot is [refactor/sdl-main-callbacks at d44530d](https://github.com/jeryllah0815/JGameEngine/tree/d44530d69ce4ed846cde545cb7c73d968c7edb1f). For runtime coverage and remaining Windows checks, see [Milestone Checks](<Obsidian/Systems/Milestone Checks.md>).

## Historical vault checks at d44530d

| Check | Result |
| --- | --- |
| Notes | 93 with frontmatter and unique filenames |
| Links | 769 directed links between notes, 580 unique undirected pairs |
| Navigation | All 93 notes reachable from Home following outgoing links, no orphans or broken note links |
| Diagrams | 32 Mermaid blocks rendered in headless Chromium using Mermaid 11.4.1 |
| Exports | 32 standalone SVGs parsed as XML with positive dimensions |
| Architecture canvas | 30 note cards in eight groups, 33 connections, one connected component |
| Source links | 361 references to 116 distinct files checked against the Git tree at the pinned revision |
| Configuration | Shared settings parsed as JSON, Graph and Canvas enabled |

## Detached windows at d44530d

The Linux test used the pushed `ImGuiLayer.cpp`, rebuilt and linked into the existing CMake/Ninja editor build with the internal profiler and Tracy enabled. X11 ran under Xvfb with Mesa Lavapipe. Synchronization validation was requested. The test runs reported no Vulkan validation errors.

| Exercise | Observation |
| --- | --- |
| 0K.6B · Detach Viewport, drag it over the dockspace and release | X11 reported `_NET_WM_WINDOW_OPACITY` of 2147483647, about half opacity, while hovering the target. The panel docked back into the editor |
| 0K.6C · Open Profiler and Inspector as separate windows | Each named the main SDL window in `WM_TRANSIENT_FOR`. The relationship also held after restoring a saved layout |
| Activate another app, then click each editor window in turn | Xfwm4 raised all three above the other app and kept the clicked one active. The other app could still come forward |
| Minimize, restore and exit | Xfwm4 hid and restored the group together. The editor shut down cleanly |

See [Detached Windows](<Obsidian/Systems/Detached Windows.md>) for the backend code and diagrams. The opacity test measured the requested property. Visible blending, DPI changes and native Windows focus, minimize and drag behavior still need desktop checks. The older test below used a different default parent setting.

## Historical ECS design examples at d44530d

The first two C++ blocks in [Entity Lifetime](<Obsidian/Roadmap/Entity Lifetime.md>) were extracted into an isolated header and translation unit. GCC 14.2 passed the six static assertions in C++20 mode, also with `-Wall -Wextra -Wpedantic -Werror`. This covers the example handle’s size, copyability, default value and equality. The world, storage, hierarchy and benchmark cases are proposals. The editor still runs `DemoScene`.

## Earlier window callbacks and Vulkan resize at 3881119

The Linux editor at `3881119` built and linked with the internal profiler and Tracy enabled. The test build used CMake Release with `-O0 -DNDEBUG`, Xvfb, SDL3 X11 and Mesa Lavapipe. The Khronos validation layer was loaded with synchronization validation requested. No Vulkan validation errors were reported.

| Exercise | Observation |
| --- | --- |
| Drag the scene panel from 800 × 500 to 320 × 380 | A Tracy capture recorded 205 `PrepareFrame` calls, 205 `WaitUntilAvailable` calls and 66 `ApplyPendingSceneResize` scopes. No `WaitIdle` or `RecreateSwapchain` scope was recorded during this capture |
| Detach and resize the viewport, minimize the main window, restore and close the detached viewport | Animation and camera input continued while the main window was minimized. Closing the detached viewport left the editor running |
| Exercise right-click capture, release, Escape and loss of focus | Capture began over the image and released on each exit path |
| Move the main window and then apply 36 size requests | Movement produced no main recreation logs. The resize produced 19 rebuild messages and settled at 1000 × 860 |
| Select a frame after a separate panel drag | The [captured hierarchy](Obsidian/Attachments/Profiler-Scene-Resize.png) shows the slot wait and target replacement beneath `BuildUI → PrepareFrame` |
| Close the main window | The editor exited cleanly |

The resize scope starts only when the active slot needs replacement. Its count measures replacements across both slots. These observations describe the test workload. Timing and rebuild counts depend on platform, device and driver. The software Vulkan runs cannot establish Windows title-bar or focus latency.

See [Window Performance](<Obsidian/Systems/Window Performance.md>) for the reproduction steps and [Scene Target Resize](<Obsidian/Architecture/Scene Target Resize.md>) for the two-slot example. Exports 24–26 in [Diagram Exports](<Obsidian/Diagram Exports.md>) cover target replacement, fence placement and spike investigation.

## Repeat the graph check

Run from the repository root with Python 3.10 or newer.

```sh
python doc/tools/validate_obsidian.py --export jgame-doc-graph.json
```

The validator checks frontmatter, note links, connectivity, Mermaid fences and graph settings. The directed navigation, source paths, Canvas endpoints, SVG parsing and browser rendering were checked separately. Obsidian desktop itself was not launched.

## After editing diagrams

1. Update the Mermaid block and the surrounding wikilinks in the source note.
2. Render the block using Mermaid. Use SVG text labels with `htmlLabels` disabled for a portable export.
3. Update the matching file under `Obsidian/Attachments/Diagrams` and the [diagram index](<Obsidian/Diagram Exports.md>). Check arrow labels and text at the intended display size.
4. If a note moves, check file cards in [Architecture.canvas](Obsidian/Architecture.canvas) as well as the graph.
