# JGameEngine documentation

Open `docs/Obsidian` using **Open folder as vault** in Obsidian, then open [Home](Obsidian/Home.md). Keep the included `.obsidian` folder when copying the vault. Graph view, backlinks, Mermaid diagrams, and the architecture canvas use built-in Obsidian features; no community plugins are required.

The notes document source commit `e66743dfb552497bbb4e1f706721a7772c691171` on `dev`. Planned work is labelled separately. Start with [Architecture Overview](<Obsidian/Architecture/Architecture Overview.md>) or [Class Relationships](<Obsidian/Architecture/Class Relationships.md>).

Validate wikilinks and graph connectivity from the repository root:

```sh
python docs/tools/validate_obsidian.py
```

Export a machine-readable graph if needed:

```sh
python docs/tools/validate_obsidian.py --export /tmp/jgame-doc-graph.json
```

The exported JSON is a diagnostic artifact, not an Obsidian database. Obsidian builds its graph directly from the Markdown wikilinks. See [Obsidian Guide](<Obsidian/Obsidian Guide.md>) for filters and maintenance.

Standalone SVG diagrams are indexed in [Diagram Exports](<Obsidian/Diagram Exports.md>). Their editable Mermaid sources remain in the linked notes. The native `Architecture.canvas` file provides a movable class map in Obsidian.

See [VALIDATION.md](VALIDATION.md) for the checks performed and their limits.
