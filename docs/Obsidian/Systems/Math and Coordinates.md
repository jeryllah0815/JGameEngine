---
type: system
status: implemented
subsystem: math
source_commit: e66743dfb552497bbb4e1f706721a7772c691171
tags:
  - jgameengine
  - math
  - system
---

# Math and Coordinates

`Core::Math` provides aliases for GLM vectors, matrices, and quaternions. These aliases add engine names without introducing a wrapper object or hiding GLM's representation.

| Engine name | GLM type |
| --- | --- |
| `Vec2`, `Vec3`, `Vec4` | `glm::vec2`, `glm::vec3`, `glm::vec4` |
| `Mat3`, `Mat4` | `glm::mat3`, `glm::mat4` |
| `Quat` | `glm::quat` |

`MatrixFunctions.h` contains `ToRadians`, `CreateRotationZ`, `CreateLookAt`, and `CreatePerspectiveZeroToOne`. The latter two explicitly call `lookAtRH` and `perspectiveRH_ZO`; they do not depend on a global left-handed/depth-range macro.

[[Coordinate Conventions]] describes the right-handed world, camera direction, and matrix order. [[VulkanContext]] builds the demo matrices, applies its Vulkan projection Y adjustment, and uploads a [[UniformBufferObject]].

There is no `Camera` or `Transform` class yet. The helpers make these future responsibilities easier to separate without changing the world convention. See [[API Boundaries]] and [[Rendering Roadmap]].

## Source

- [`core/src/Math/Math.h`](https://github.com/jeryllah0815/JGameEngine/blob/e66743dfb552497bbb4e1f706721a7772c691171/core/src/Math/Math.h)
- [`core/src/Math/MatrixFunctions.h`](https://github.com/jeryllah0815/JGameEngine/blob/e66743dfb552497bbb4e1f706721a7772c691171/core/src/Math/MatrixFunctions.h)
