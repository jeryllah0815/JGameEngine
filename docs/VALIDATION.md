# Documentation validation

Snapshot: `e66743dfb552497bbb4e1f706721a7772c691171` (`dev`), checked on 2026-12-10.

## Checks completed

- 50 Markdown notes with frontmatter and unique note filenames.
- 443 distinct directed note links; 336 relationships when treated as undirected graph edges.
- Every note resolves into the component containing `Home`; zero unresolved note links and zero orphan notes.
- Mermaid blocks are fenced correctly. All 16 diagrams were rendered with Mermaid in headless Chromium, including class charts, sequence diagrams, and flowcharts.
- 16 standalone SVG exports are valid XML with explicit dimensions.
- The architecture canvas is valid JSON with 14 existing note cards and 14 valid edges.
- All 126 pinned source references point to files in the documented source snapshot.
- Obsidian core-plugin settings enable Graph view and Canvas. Shared app/graph configuration files are valid JSON.
- The documentation validator passed temporary fixtures covering successful validation and 13 invalid-link, metadata, configuration, and connectivity cases.

Obsidian desktop itself was not launched in this environment. Its graph was checked through note-link resolution, connectivity, and configuration rather than a desktop UI test. Diagrams were actually rendered separately; the Python validator alone only checks Mermaid fencing and diagram kinds.

## Repeat the graph checks

From the repository root:

```sh
python docs/tools/validate_obsidian.py
python docs/tools/validate_obsidian.py --export /tmp/jgame-doc-graph.json
```

The JSON export contains nodes, directed edges, and metrics. Obsidian does not import it: the application indexes the vault's normal Markdown wikilinks itself.

These checks validate documentation structure and the documented snapshot. They do not replace compilation, Vulkan validation layers, or runtime graphics testing. No engine source code was modified for this documentation task.
