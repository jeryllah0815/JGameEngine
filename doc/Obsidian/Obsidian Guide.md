---
type: guide
status: reference
subsystem: documentation
source_commit: d44530d69ce4ed846cde545cb7c73d968c7edb1f
tags:
  - jgameengine
  - documentation
  - guide
---

# Obsidian Guide

## Open the correct folder

In Obsidian, choose **Open folder as vault** and select `doc/Obsidian`. Open [[Home]]. This folder includes a `.obsidian` configuration with the built-in Graph view enabled. Restricted mode can stay enabled.

The vault and its links remain usable if you copy this entire folder elsewhere. Source references are pinned GitHub links, with repository-relative paths as their labels, so code inspection needs repository access and a network connection.

## Graph view

Open the command palette and run **Graph view: Open graph view**. For one class, open [[VulkanContext]], [[ViewportPanel]] or [[Application]], then run **Graph view: Open local graph**. A local depth of 1 or 2 is useful for class relationships.

Edges come from real wikilinks in note prose and relationship lists. Mermaid arrows are visual explanations. They do not create Obsidian graph edges. Names such as [[VulkanFrameResource]] link to separate notes, and Backlinks shows the incoming references.

The supplied graph groups colour classes, systems, architecture, concepts, and roadmap notes. These search terms narrow the view.

| Search | Purpose |
| --- | --- |
| `tag:#sdl` | SDL callbacks, event routing and runtime behavior |
| `tag:#windowing` | [[Detached Windows]], [[Window Performance]], [[Swapchain Recreation]], [[Scene Target Resize]] and [[Synchronization]] |
| `tag:#ecs` | Implemented [[ECS System]], [[ECS Ownership and Lifetimes]], [[ECS Verification]] and the planned [[Hybrid ECS]] |
| `tag:#profiling` | [[CPU Profiling]], recording, history and panel notes |
| `tag:#editor` | Panels and platform integration |
| `tag:#vulkan` | Backend resources |
| `path:Classes` | Class and namespace references |
| `path:Architecture` | Diagrams and ownership notes |
| `path:Concepts` | Vulkan and math explanations |
| `path:Roadmap` | Proposed features |
| `-path:Roadmap` | Exclude future work |

The default graph hides tag nodes. Turn on Tags in graph filters if you want tag nodes. If your existing Obsidian settings override the supplied ones, enable Graph view under Core plugins and clear the graph search/filter first.

## Diagrams and canvas

Mermaid class, flow, and sequence diagrams render in Reading view or Live Preview. Use [[Class Relationships]] for detailed class charts and [Architecture.canvas](Architecture.canvas) for a native Obsidian canvas. The **Callbacks and window performance** group above CPU profiling links the application entry points to both resize paths. The left column groups [[Detached Windows]] with its platform layer and connects [[Hybrid ECS]] work to [[DemoScene]]. The ECS cards below show the implemented owners and verification routes. Click through to the notes for details.

[[Diagram Exports]] links to standalone SVG versions in `Attachments/Diagrams`. They are convenient for sharing outside Obsidian. The Mermaid blocks remain the editable source, so regenerate the corresponding exports after changing a diagram.

## Keep it current

When changing code, update its class note, relevant flow diagrams, and normal wikilinks together. Keep note filenames unique across the vault. Each note’s `source_commit` identifies the reviewed snapshot. `status: planned` separates designs from implemented code.

Run this command from the repository root to check links and graph connectivity.

```sh
python doc/tools/validate_obsidian.py
```

The validator checks note structure, links, and graph connectivity. It does not launch Obsidian or prove that Vulkan code is correct. This vault also includes Markdown-native diagrams so it remains readable without a plugin installation.
