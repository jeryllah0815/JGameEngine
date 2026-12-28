# JGameEngine documentation

Open `doc/Obsidian` as a vault and start at [Home](Obsidian/Home.md). Keep the hidden `.obsidian` directory when copying the vault. Graph view, backlinks, Mermaid and Canvas use built-in Obsidian features.

The earlier rendering and window notes describe [refactor/sdl-main-callbacks at d44530d](https://github.com/jeryllah0815/JGameEngine/tree/d44530d69ce4ed846cde545cb7c73d968c7edb1f). The demo renders two instances of an OBJ mesh into a dockable scene viewport. Planned work lives in the [roadmap](<Obsidian/Roadmap/Rendering Roadmap.md>).

## Reading routes

- [Architecture overview](<Obsidian/Architecture/Architecture Overview.md>) and [class charts](<Obsidian/Architecture/Class Relationships.md>) explain the main owners. Open [Architecture.canvas](Obsidian/Architecture.canvas) in Obsidian for the movable map.
- [Application lifecycle](<Obsidian/Architecture/Application Lifecycle.md>) and [core runtime](<Obsidian/Systems/Core Runtime.md>) follow SDL events, visible ticks and idle behavior.
- [Detached windows](<Obsidian/Systems/Detached Windows.md>) explains the 0K.6 drag filter, translucent docking preview and group activation. Use [Milestone checks](<Obsidian/Systems/Milestone Checks.md>) to try them on your desktop.
- [Window performance](<Obsidian/Systems/Window Performance.md>) uses a captured profiler frame to distinguish waits from allocations. Compare [scene target resizing](<Obsidian/Architecture/Scene Target Resize.md>) with [main swapchain recreation](<Obsidian/Architecture/Swapchain Recreation.md>).
- [Frame flow](<Obsidian/Architecture/Vulkan Frame Flow.md>) and [offscreen rendering](<Obsidian/Architecture/Offscreen Rendering.md>) trace the scene texture to a docked or detached panel.
- [Editor and docking](<Obsidian/Systems/Editor and Docking.md>) covers panel creation, mouse capture and the ImGui integration.
- [CPU profiling](<Obsidian/Systems/CPU Profiling.md>) walks through a frame spike, scope timings and optional Tracy capture.
- [Asset pipeline](<Obsidian/Systems/Asset Pipeline.md>) follows mesh import, material creation and upload.
- [Diagram exports](<Obsidian/Diagram Exports.md>) pairs standalone SVGs with their Mermaid sources.

## ECS milestone

The ECS notes describe [feature/ecs at 824db8f](https://github.com/jeryllah0815/JGameEngine/tree/824db8f461624149f05616e488c13f7c1dcd1824). Start with [ECS System](<Obsidian/Systems/ECS System.md>), [ownership and lifetimes](<Obsidian/Architecture/ECS Ownership and Lifetimes.md>) and [verification](<Obsidian/Systems/ECS Verification.md>). Entity generations, sparse storage, guarded queries, command buffers and immediate deferred editing are implemented. Scene integration, hierarchy and archetypes remain planned in [Hybrid ECS](<Obsidian/Roadmap/Hybrid ECS.md>). Older rendering and window notes retain their original source revision and historical validation results.

## Maintenance

See the [Obsidian guide](<Obsidian/Obsidian Guide.md>), [C++ conventions](CODING_STYLE.md) and [validation report](VALIDATION.md). From the repository root run the following checks. The second command also creates a JSON report for inspection. Obsidian builds its graph from the note links directly.

```sh
python doc/tools/validate_obsidian.py
python doc/tools/validate_obsidian.py --export jgame-doc-graph.json
```
