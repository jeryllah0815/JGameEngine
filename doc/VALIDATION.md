# Documentation validation

The reviewed engine snapshot is [dev at e027579](https://github.com/jeryllah0815/JGameEngine/tree/e027579d0c0cb4d3f9aeb7715ead6ed54f089f8b). For runtime coverage and remaining Windows checks, see [Milestone Checks](<Obsidian/Systems/Milestone Checks.md>).

## Vault checks

| Check | Result |
| --- | --- |
| Notes | 80 with frontmatter and unique filenames |
| Links | 563 directed links between notes, 434 unique undirected pairs |
| Navigation | All 80 notes reachable from Home following outgoing links, no orphans or broken note links |
| Diagrams | 19 Mermaid blocks rendered in headless Chromium using Mermaid 11.4.1 |
| Exports | 19 standalone SVGs parsed as XML with positive dimensions |
| Architecture canvas | 16 note cards in four groups, 18 connections, one connected component |
| Source links | 298 references to 105 distinct files checked against the Git tree at the pinned revision |
| Configuration | Shared settings parsed as JSON, Graph and Canvas enabled |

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
