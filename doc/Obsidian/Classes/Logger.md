---
type: class
status: implemented
subsystem: diagnostics
source_commit: e66743dfb552497bbb4e1f706721a7772c691171
tags:
  - class
  - diagnostics
---

# Logger

`Core::Logger` wraps spdlog with two process-wide logger instances.

| Logger | Access | Macros |
|---|---|---|
| `CORE` | `GetCoreLogger()` | `ENGINE_LOG_TRACE/INFO/WARN/ERROR/CRITICAL` |
| `APP` | `GetClientLogger()` | `LOG_TRACE/INFO/WARN/ERROR/CRITICAL` |

`Init()` creates coloured stdout sinks, sets the pattern to timestamp/name/message, and enables trace-level output. [[Application]] invokes it in its constructor before using other engine services.

## Ownership and constraints

Static `std::shared_ptr<spdlog::logger>` members keep the loggers alive. Accessors return mutable references to those pointers; callers must not assume they are independent logger copies. Initialization is expected before logging. There is no engine shutdown or idempotent reinitialization wrapper around spdlog registration.

[[Assertions]] use the appropriate error macro before breaking/aborting. Most runtime and Vulkan classes use the core logger; see [[Core Runtime]] and [[Build and Dependencies]].

## Source

- `core/src/Debug/Logger.h` — [source](https://github.com/jeryllah0815/JGameEngine/blob/e66743dfb552497bbb4e1f706721a7772c691171/core/src/Debug/Logger.h)
- `core/src/Debug/Logger.cpp` — [source](https://github.com/jeryllah0815/JGameEngine/blob/e66743dfb552497bbb4e1f706721a7772c691171/core/src/Debug/Logger.cpp)
