# Documentation validation

The reviewed engine snapshot is [feature/profiler at 65919ca](https://github.com/jeryllah0815/JGameEngine/tree/65919caa53016e43f2d040fc09d3c833cd3f4b57). For runtime coverage and remaining Windows checks, see [Milestone Checks](<Obsidian/Systems/Milestone Checks.md>).

## Vault checks

| Check | Result |
| --- | --- |
| Notes | 86 with frontmatter and unique filenames |
| Links | 632 directed links between notes, 484 unique undirected pairs |
| Navigation | All 86 notes reachable from Home following outgoing links, no orphans or broken note links |
| Diagrams | 23 Mermaid blocks rendered in headless Chromium using Mermaid 11.4.1 |
| Exports | 23 standalone SVGs parsed as XML with positive dimensions |
| Architecture canvas | 20 note cards in five groups, 22 connections, one connected component |
| Source links | 319 references to 116 distinct files checked against the Git tree at the pinned revision |
| Configuration | Shared settings parsed as JSON, Graph and Canvas enabled |

## Profiler milestone

Open [CPU Profiling](<Obsidian/Systems/CPU Profiling.md>) from Home. Follow its links to the recorder, scope guard, history, panel and hierarchy notes. The four new exports are numbered 20–23 in [Diagram Exports](<Obsidian/Diagram Exports.md>). The Canvas links the profiler to its editor base class.

The Linux editor built and linked with the internal profiler and Tracy enabled. A virtual X11 display was used for a panel smoke test. The captured timings illustrate how to read the hierarchy. They are unsuitable for comparing hardware performance.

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
