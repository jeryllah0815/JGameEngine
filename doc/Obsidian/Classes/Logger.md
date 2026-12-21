---
type: class
status: implemented
subsystem: runtime
source_commit: e027579d0c0cb4d3f9aeb7715ead6ed54f089f8b
tags:
  - jgameengine
  - runtime
  - class
---

# Logger

The CORE and APP spdlog loggers share a mutex-protected console sink and an append-mode file sink at `logs/JGameEngine.log` relative to the working directory. `ENGINE_LOG_*` selects CORE and `LOG_*` selects APP.

The sink keeps the most recent 2,000 messages. Each `LogMessage` contains an increasing ID, severity and formatted text. `GetRecentMessages` returns a snapshot for [[ConsolePanel]]. `ClearRecentMessages` clears the in-memory history while preserving the file.

[[VulkanValidator]] forwards diagnostics here. When investigating a new run, use timestamps because the file spans launches. See [[Assertions]].

## Source

- [core/src/Debug/Logger.h](https://github.com/jeryllah0815/JGameEngine/blob/e027579d0c0cb4d3f9aeb7715ead6ed54f089f8b/core/src/Debug/Logger.h)
- [core/src/Debug/Logger.cpp](https://github.com/jeryllah0815/JGameEngine/blob/e027579d0c0cb4d3f9aeb7715ead6ed54f089f8b/core/src/Debug/Logger.cpp)
