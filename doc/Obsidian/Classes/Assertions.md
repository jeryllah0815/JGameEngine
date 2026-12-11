---
type: concept
status: implemented
subsystem: diagnostics
source_commit: e66743dfb552497bbb4e1f706721a7772c691171
tags:
  - diagnostics
  - concept
---

# Assertions

`ENGINE_CORE_ASSERT` and `ENGINE_ASSERT` express fatal invariants, including Vulkan result checks. They route failures through [[Logger]] before triggering a debug break/trap and calling `std::abort()` if execution continues.

## Supported forms

```cpp
ENGINE_CORE_ASSERT(result == VK_SUCCESS);
ENGINE_CORE_ASSERT(result == VK_SUCCESS, "Image allocation failed!");
ENGINE_CORE_ASSERT(
    file.is_open(),
    std::format("Could not open shader '{}'", filepath));
```

The public macro selector supports a condition alone or a condition plus one message expression. Use a preformatted message for variable details; it is not a general variadic formatting interface.

## Behavior

- Conditions must not be pointer or array types; a `static_assert` asks for an explicit boolean expression.
- A single-statement `do { ... } while (false)` wrapper supports ordinary conditional use.
- A no-message failure includes the expression, source filename, and line.
- The header defines `ENGINE_ENABLE_ASSERTS` itself, so the current implementation remains enabled independently of release/debug build selection.
- MSVC uses `__debugbreak()`; GCC/Clang use `__builtin_trap()`.

This is fatal error handling rather than recoverable failure propagation. [[VulkanContext]] and resource owners rely on it for required Vulkan operations. [[Core Types]] includes the assertion header; [[Build and Dependencies]] records the C++20/MSVC preprocessor settings used by the project.

## Source

- `core/src/Debug/Assert.h` — [source](https://github.com/jeryllah0815/JGameEngine/blob/e66743dfb552497bbb4e1f706721a7772c691171/core/src/Debug/Assert.h)
- `core/src/Core/base.h` — [source](https://github.com/jeryllah0815/JGameEngine/blob/e66743dfb552497bbb4e1f706721a7772c691171/core/src/Core/base.h)
- `CMakeLists.txt` — [source](https://github.com/jeryllah0815/JGameEngine/blob/e66743dfb552497bbb4e1f706721a7772c691171/CMakeLists.txt)
