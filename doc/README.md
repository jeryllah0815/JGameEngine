# JGameEngine documentation

Open `doc/Obsidian` as a vault and start at [Home](Obsidian/Home.md). Keep the hidden `.obsidian` directory when copying the vault. Graph view, backlinks, Mermaid and Canvas use built-in Obsidian features.

The notes describe [feature/profiler at 65919ca](https://github.com/jeryllah0815/JGameEngine/tree/65919caa53016e43f2d040fc09d3c833cd3f4b57). The demo renders two instances of an OBJ mesh into a dockable scene viewport. Planned work lives in the [roadmap](<Obsidian/Roadmap/Rendering Roadmap.md>).

## Reading routes

- [Architecture overview](<Obsidian/Architecture/Architecture Overview.md>) and [class charts](<Obsidian/Architecture/Class Relationships.md>) explain the main owners. Open [Architecture.canvas](Obsidian/Architecture.canvas) in Obsidian for the movable map.
- [Frame flow](<Obsidian/Architecture/Vulkan Frame Flow.md>) and [offscreen rendering](<Obsidian/Architecture/Offscreen Rendering.md>) trace the scene texture to a docked or detached panel.
- [Editor and docking](<Obsidian/Systems/Editor and Docking.md>) covers panel creation, mouse capture and the ImGui integration.
- [CPU profiling](<Obsidian/Systems/CPU Profiling.md>) walks through a frame spike, scope timings and optional Tracy capture.
- [Asset pipeline](<Obsidian/Systems/Asset Pipeline.md>) follows mesh import, material creation and upload.
- [Diagram exports](<Obsidian/Diagram Exports.md>) pairs standalone SVGs with their Mermaid sources.

## Maintenance

See the [Obsidian guide](<Obsidian/Obsidian Guide.md>), [C++ conventions](CODING_STYLE.md) and [validation report](VALIDATION.md). From the repository root run the following checks. The second command also creates a JSON report for inspection. Obsidian builds its graph from the note links directly.

```sh
python doc/tools/validate_obsidian.py
python doc/tools/validate_obsidian.py --export jgame-doc-graph.json
```
