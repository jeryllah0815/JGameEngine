# JGameEngine — Dev Log & Documentation

> A personal C++ game engine built from scratch. This document tracks architecture decisions, feature progress, and implementation notes.

---

## Table of Contents
- [Project Overview](#project-overview)
- [Architecture](#architecture)
- [Feature Progress](#feature-progress)
- [Implementation Notes](#implementation-notes)
- [Changelog](#changelog)
- [Roadmap](#roadmap)
- [Resources & References](#resources--references)

---

## Project Overview

| Field        | Details                          |
|--------------|----------------------------------|
| **Engine**   | JGameEngine                      |
| **Language** | C++ 17                           |
| **Build**    | CMake 3.20+                      |
| **Platform** | Windows (Linux/macOS planned)    |
| **Renderer** | OpenGL (Vulkan planned)          |
| **Started**  | 2026-03-29                       |
| **Status**   | 🟡 In Progress                   |

### Goals
- Learn how a game engine works from the ground up
- Build a reusable foundation for future game projects
- Keep it simple, well-documented, and cross-platform

---

## Architecture

```
JGameEngine/
├── core/
|   └── src/
│       └── main.cpp        # Entry point
├── vendor/             # Third-party libraries
└── CMakeLists.txt
```

### Core Systems
| System         | Description                              | Status      |
|----------------|------------------------------------------|-------------|
| Application    | Main loop, lifecycle management          | 🔴 Not started |
| Window         | OS window creation via GLFW/SDL          | 🔴 Not started |
| Event System   | Input events, window events              | 🔴 Not started |
| Renderer       | Drawing API abstraction                  | 🔴 Not started |
| ECS            | Entity Component System                  | 🔴 Not started |
| Input          | Keyboard & mouse polling                 | 🔴 Not started |
| Logger         | Debug logging (spdlog)                   | 🔴 Not started |
| Audio          | Sound playback                           | 🔴 Not started |

---

## Feature Progress

### 🟢 Completed
- [ ] 

### 🟡 In Progress
- [ ] Project setup — CMake + folder structure

### 🔴 Not Started
- [ ] Window creation
- [ ] OpenGL context
- [ ] Input handling
- [ ] 2D renderer
- [ ] Shader loading
- [ ] Texture loading
- [ ] Entity Component System
- [ ] Scene management
- [ ] Camera system
- [ ] Audio system
- [ ] Debug UI (ImGui)
- [ ] 3D renderer
- [ ] Physics integration

---

## Implementation Notes

### 2026-03-29 — Project Setup
- Set up CMake with Visual Studio 2022 on Windows
- Target: C++17
- Build output goes to `build/`
- Lets see how long I can keep this up 
- Next step: add GLFW for windowing

## Changelog

### v0.0.1 — 2026-03-29
- Initial project setup
- CMake configured
- Hello World console output

---

## Roadmap

### Milestone 1 — Hello Window
- [ ] Add GLFW via vcpkg
- [ ] Open an OS window
- [ ] Handle close event

### Milestone 2 — Hello Triangle
- [ ] Set up OpenGL context
- [ ] Write first vertex + fragment shader
- [ ] Render a triangle on screen

### Milestone 3 — Input & Loop
- [ ] Keyboard input
- [ ] Fixed timestep game loop
- [ ] Delta time

### Milestone 4 — 2D Rendering
- [ ] Texture loading (stb_image)
- [ ] Sprite rendering
- [ ] Basic camera

### Milestone 5 — ECS
- [ ] Entity/Component design
- [ ] Transform component
- [ ] Render component

---

## Resources & References

| Resource | Link |
|---|---|
| CMake Docs | [cmake.org/documentation](https://cmake.org/cmake/help/latest/) |