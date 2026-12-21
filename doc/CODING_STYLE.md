# C++ layout and include conventions

These conventions apply to `core/src` and `editor/src`. Keep vendored code in
`core/external` in its upstream style. Use clang-format **18** with the repository's
[configuration](../.clang-format).

From the repository root, use `bash tools/format.sh` on Linux or
`.\tools\format.bat` in PowerShell. Both scripts edit C++ files in place under
`core/src` and `editor/src`. Review the diff before committing. For a read-only
check on a single file, run `clang-format --dry-run --Werror --style=file core/src/Core/Application.cpp`.

The project uses four spaces, Allman braces and a 120-column limit. Short
inline accessors may stay on one line.

## Includes

1. In engine `.cpp` files, put `pch.h` first, followed by the matching header.
   Editor sources do not use the engine PCH.
2. Follow with standard-library headers, third-party headers, and project headers
   in separate groups. Sort each group manually. The configuration preserves include order.
3. Use angle brackets for standard/third-party headers and quotes for project
   headers. Project includes use paths relative to `core/src`. The matching header
   in a `.cpp` may use its basename.
4. Headers must compile independently. Include the standard headers and complete
   types they use; forward-declare pointer/reference dependencies when possible.
   A default argument or inline method may require the complete type.
5. `Core/base.h` provides ownership aliases, visibility, fixed-width integers,
   assertions and logging. Include narrower headers directly when appropriate.
6. A PCH is a build optimization, not a dependency contract. Source files must
   compile without the PCH's declarations.

## Classes and functions

Use this order for declarations within the public, protected and private sections.

1. Public aliases/types when needed.
2. Constructors, destructor and static factories when present.
3. Lifecycle and other operations in their logical execution order.
4. Queries and accessors, followed by deleted copy/move operations.
5. Protected extension hooks and accessors.
6. Private implementation functions.
7. Private data, in a separate final `private:` section if there are private methods.

In `.cpp` files, define members in header declaration order. Keep implementation-only
free functions/types in an anonymous namespace. Use `override` without repeating
`virtual` in derived classes. Keep intentionally unused parameters when they describe a shared interface.

## Member variables and ownership

- Use `m_PascalCase` for private instance members and `s_PascalCase` for private
  static members. Preserve public field names unless changing that API deliberately.
- Group constants first, then borrowed dependencies, owned resources, and associated
  configuration/runtime state. Keep related fields together rather than sorting by type.
- **Dependency order takes precedence:** an owning member must be declared before a
  member that depends on it. Members initialize in declaration order and are destroyed
  in reverse order. Constructor initializer lists must match declaration order.
- Do not reorder vertex, uniform, push-constant, serialized, or other layout-sensitive
  data for appearance. Its ordering is an interface contract.
- Resource-owning classes explicitly disable copy/move when ownership cannot be transferred
  safely. Do not introduce implicit ownership transfers during cleanup.
- Keep shader-facing names consistent with their contents. For example, the C++ UBO member
  `LightIntensity` maps to GLSL `LightColorIntensity`, packing RGB color and scalar intensity.

## Scope of cleanup

Remove unused includes, unused private state, and commented-out implementations.
Keep public interfaces and runtime behavior stable unless a change is deliberate and
all callers are updated. In particular, formatting must not alter Vulkan synchronization,
GPU data layout, resource lifetime requirements, or assertion policy.
