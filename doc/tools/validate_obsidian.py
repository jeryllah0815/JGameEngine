#!/usr/bin/env python3
"""Check the linked Markdown vault using only Python's standard library.

Usage: python docs/tools/validate_obsidian.py [VAULT] [--export graph.json]
The default vault is docs/Obsidian, independent of the working directory.
Frontmatter checking supports this vault's simple top-level fields and tag lists;
it is deliberately not a general YAML parser. Mermaid fences and diagram kinds
are checked, but this tool does not claim to render or fully parse Mermaid.
"""

from __future__ import annotations

import argparse
import json
import posixpath
import re
import sys
from collections import defaultdict
from dataclasses import dataclass
from pathlib import Path
from urllib.parse import unquote, urlsplit


REQUIRED_FIELDS = {"type", "status", "tags", "source_commit"}
MERMAID_KINDS = {
    "architecture-beta", "block-beta", "classDiagram", "erDiagram", "flowchart",
    "gantt", "gitGraph", "graph", "journey", "kanban", "mindmap", "packet-beta",
    "pie", "quadrantChart", "requirementDiagram", "sankey-beta", "sequenceDiagram",
    "stateDiagram", "stateDiagram-v2", "timeline", "xychart-beta",
}
WIKILINK = re.compile(r"!?\[\[([^\]\n]+)\]\]")
MARKDOWN_LINK = re.compile(r"!?\[[^\]\n]*\]\((<[^>]+>|[^)\n]+)\)")


@dataclass
class Note:
    path: Path
    name: str
    title: str
    metadata: dict[str, str]
    tags: list[str]
    visible: list[tuple[int, str]]
    headings: set[str]
    blocks: set[str]
    mermaid_count: int


def anchor(text: str) -> str:
    """Compare both Obsidian heading text and conventional Markdown slugs."""
    text = re.sub(r"[*_`~]", "", unquote(text)).strip().casefold()
    return re.sub(r"\s+", " ", text)


def slug(text: str) -> str:
    return re.sub(r"[^\w\s-]", "", anchor(text)).replace(" ", "-")


def parse_note(path: Path, vault: Path) -> tuple[Note, list[str]]:
    name = path.relative_to(vault).with_suffix("").as_posix()
    errors: list[str] = []
    lines = path.read_text(encoding="utf-8-sig").splitlines()
    metadata: dict[str, str] = {}
    tags: list[str] = []
    body_start = 0
    if lines and lines[0] == "---" and "---" in lines[1:]:
        body_start = lines.index("---", 1) + 1
        tag_list = False
        for line in lines[1:body_start - 1]:
            field = re.match(r"^([A-Za-z_][\w-]*):\s*(.*)$", line)
            if field:
                key, value = field.groups()
                metadata[key] = value.strip().strip("\"'")
                tag_list = key == "tags"
                if tag_list and value.strip().startswith("["):
                    tags.extend(x.strip().strip("\"'") for x in value.strip()[1:-1].split(",") if x.strip())
            elif tag_list:
                item = re.match(r"^\s*-\s+(.+)$", line)
                if item:
                    tags.append(item[1].strip().strip("\"'"))
        for field in sorted(REQUIRED_FIELDS - metadata.keys()):
            errors.append(f"{name}: missing frontmatter field '{field}'")
        for field in ("type", "status", "source_commit"):
            if field in metadata and not metadata[field]:
                errors.append(f"{name}: empty frontmatter field '{field}'")
        if not tags:
            errors.append(f"{name}: frontmatter must include at least one tag")
    else:
        errors.append(f"{name}: missing or unclosed YAML frontmatter")

    visible: list[tuple[int, str]] = []
    headings: set[str] = set()
    blocks: set[str] = set()
    title = path.stem
    fence: tuple[str, int, int, bool] | None = None
    diagram_line = False
    mermaid_count = 0
    for number, line in enumerate(lines[body_start:], body_start + 1):
        delimiter = re.match(r"^\s{0,3}(`{3,}|~{3,})(.*)$", line)
        if fence:
            character, length, start, is_mermaid = fence
            if delimiter and delimiter[1][0] == character and len(delimiter[1]) >= length and not delimiter[2].strip():
                if is_mermaid and not diagram_line:
                    errors.append(f"{name}:{start}: empty Mermaid diagram")
                fence = None
            elif is_mermaid and not diagram_line:
                stripped = line.strip()
                if stripped and not stripped.startswith("%%"):
                    diagram_line = True
                    kind = stripped.split()[0].rstrip(":;")
                    if kind not in MERMAID_KINDS:
                        errors.append(f"{name}:{number}: unknown Mermaid diagram kind '{kind}'")
            continue
        if delimiter:
            is_mermaid = delimiter[2].strip().lower() == "mermaid"
            fence = (delimiter[1][0], len(delimiter[1]), number, is_mermaid)
            diagram_line = False
            mermaid_count += int(is_mermaid)
            continue
        heading = re.match(r"^\s{0,3}(#{1,6})\s+(.+?)(?:\s+#+)?\s*$", line)
        if heading:
            headings.add(anchor(heading[2]))
            headings.add(slug(heading[2]))
            if heading[1] == "#" and title == path.stem:
                title = heading[2]
        block = re.search(r"(?:^|\s)\^([\w-]+)\s*$", line)
        if block:
            blocks.add(block[1])
        # Exclude inline code as well as fenced examples from graph edges.
        visible.append((number, re.sub(r"(?<!`)(`+)(?!`).*?(?<!`)\1(?!`)", "", line)))
    if fence:
        errors.append(f"{name}:{fence[2]}: unclosed {'Mermaid ' if fence[3] else ''}code fence")
    return Note(path, name, title, metadata, tags, visible, headings, blocks, mermaid_count), errors


def validate_vault(vault: Path) -> tuple[dict, list[str]]:
    vault = vault.resolve()
    errors: list[str] = []
    if not vault.is_dir():
        return {}, [f"Vault directory does not exist: {vault}"]
    notes: dict[str, Note] = {}
    basenames: dict[str, list[str]] = defaultdict(list)
    for path in sorted(vault.rglob("*.md")):
        if any(part.startswith(".") for part in path.relative_to(vault).parts):
            continue
        try:
            note, issues = parse_note(path, vault)
        except (OSError, UnicodeError) as exc:
            errors.append(f"Cannot read {path}: {exc}")
            continue
        notes[note.name] = note
        basenames[path.stem.casefold()].append(note.name)
        errors.extend(issues)
    if not notes:
        errors.append("Vault contains no Markdown notes")
    for basename, matches in basenames.items():
        if len(matches) > 1:
            errors.append(f"Ambiguous duplicate basename '{basename}': {', '.join(matches)}")
    folded = {name.casefold(): name for name in notes}
    edges: set[tuple[str, str]] = set()

    def resolve(source: Note, target: str, fragment: str, number: int, wiki: bool) -> None:
        target = unquote(target).replace("\\", "/")
        target = target[:-3] if target.lower().endswith(".md") else target
        candidate = None
        if not target:
            candidate = source.name
        elif wiki:
            candidate = folded.get(target.lstrip("/").casefold())
            if candidate is None and "/" not in target:
                matches = basenames.get(target.casefold(), [])
                candidate = matches[0] if len(matches) == 1 else None
        if candidate is None:
            relative = posixpath.normpath(posixpath.join(posixpath.dirname(source.name), target))
            candidate = folded.get(relative.casefold())
        if candidate is None:
            errors.append(f"{source.name}:{number}: unresolved note link '{target}'")
            return
        if fragment:
            fragment = unquote(fragment)
            destination = notes[candidate]
            if fragment.startswith("^"):
                exists = fragment[1:] in destination.blocks
            else:
                exists = anchor(fragment) in destination.headings or slug(fragment) in destination.headings
            if not exists:
                errors.append(f"{source.name}:{number}: unresolved fragment '{fragment}' in '{candidate}'")
        if candidate != source.name:
            edges.add((source.name, candidate))

    for note in notes.values():
        for number, line in note.visible:
            for match in WIKILINK.finditer(line):
                destination = match[1].split("|", 1)[0].strip()
                target, _, fragment = destination.partition("#")
                # Attachments can be embedded, but are not graph note nodes.
                if Path(target).suffix and not target.lower().endswith(".md"):
                    if not (vault / target).is_file() and not (note.path.parent / target).is_file():
                        errors.append(f"{note.name}:{number}: missing attachment '{target}'")
                    continue
                resolve(note, target, fragment, number, True)
            for match in MARKDOWN_LINK.finditer(line):
                raw = match[1].strip()
                destination = raw[1:-1] if raw.startswith("<") else re.split(r'\s+[\"\']', raw, maxsplit=1)[0]
                parsed = urlsplit(destination)
                if parsed.scheme or parsed.netloc:
                    continue
                if parsed.path.lower().endswith(".md") or (not parsed.path and parsed.fragment):
                    resolve(note, parsed.path, parsed.fragment, number, False)

    adjacency: dict[str, set[str]] = {name: set() for name in notes}
    for source, target in edges:
        adjacency[source].add(target)
        adjacency[target].add(source)
    orphans = sorted(name for name, adjacent in adjacency.items() if not adjacent)
    if orphans:
        errors.append(f"Orphan notes without graph connections: {', '.join(orphans)}")
    home = folded.get("home")
    reached: set[str] = set()
    if home:
        pending = [home]
        while pending:
            current = pending.pop()
            if current not in reached:
                reached.add(current)
                pending.extend(adjacency[current] - reached)
        unreachable = sorted(notes.keys() - reached)
        if unreachable:
            errors.append(f"Notes disconnected from Home: {', '.join(unreachable)}")
    else:
        errors.append("Missing Home.md entry point")

    for filename in ("core-plugins.json", "graph.json", "app.json"):
        config = vault / ".obsidian" / filename
        if not config.exists():
            if filename == "core-plugins.json":
                errors.append("Missing .obsidian/core-plugins.json")
            continue
        try:
            data = json.loads(config.read_text(encoding="utf-8"))
            if filename == "core-plugins.json":
                enabled = (isinstance(data, list) and "graph" in data) or (isinstance(data, dict) and data.get("graph") is True)
                if not enabled:
                    errors.append("Obsidian's graph core plugin is not enabled")
            elif not isinstance(data, dict):
                errors.append(f"{filename}: configuration must be a JSON object")
        except (OSError, ValueError) as exc:
            errors.append(f"Invalid {config.relative_to(vault)}: {exc}")

    report = {
        "vault": vault.name,
        "metrics": {
            "notes": len(notes), "directed_edges": len(edges),
            "undirected_edges": len({tuple(sorted(edge)) for edge in edges}),
            "mermaid_diagrams": sum(note.mermaid_count for note in notes.values()),
            "reachable_from_home": len(reached), "orphans": len(orphans),
        },
        "nodes": [{"id": name, "path": note.path.relative_to(vault).as_posix(),
                   "title": note.title, "type": note.metadata.get("type"),
                   "status": note.metadata.get("status"), "tags": note.tags}
                  for name, note in sorted(notes.items())],
        "edges": [{"source": source, "target": target} for source, target in sorted(edges)],
    }
    return report, errors


def main() -> int:
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument("vault", nargs="?", type=Path, default=Path(__file__).resolve().parents[1] / "Obsidian")
    parser.add_argument("--export", type=Path, help="Write graph JSON after successful validation")
    args = parser.parse_args()
    report, errors = validate_vault(args.vault)
    if report:
        print("Vault:", ", ".join(f"{key}={value}" for key, value in report["metrics"].items()))
    if errors:
        for error in errors:
            print(f"ERROR: {error}", file=sys.stderr)
        return 1
    if args.export:
        args.export.parent.mkdir(parents=True, exist_ok=True)
        args.export.write_text(json.dumps(report, indent=2, ensure_ascii=False) + "\n", encoding="utf-8")
        print(f"Exported graph: {args.export}")
    print("PASS: note links, metadata, connectivity, fences, and graph configuration")
    return 0


if __name__ == "__main__":
    raise SystemExit(main())
