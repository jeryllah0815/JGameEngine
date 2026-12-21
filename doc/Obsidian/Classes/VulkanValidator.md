---
type: class
status: implemented
subsystem: vulkan
source_commit: e027579d0c0cb4d3f9aeb7715ead6ed54f089f8b
tags:
  - jgameengine
  - vulkan
  - class
---

# VulkanValidator

## Responsibility and interface

`Core::VulkanValidator` configures Vulkan validation and manages a debug messenger for [[VulkanContext]]. `PopulateExtsAndLayers` adds `VK_LAYER_KHRONOS_validation` and `VK_EXT_debug_utils` when validation is enabled. `PopulateDebugMessengerCreateInfo` attaches messenger settings to instance creation so creation-time messages can be reported too.

Validation is enabled when `NDEBUG` is absent. Missing requested validation-layer support triggers [[Assertions]]. `InitializeDebugMessenger(instance)` installs the runtime messenger. `ShutdownDebugMessenger(instance)` destroys it before instance destruction. The class borrows the instance passed to these operations and owns its `VkDebugUtilsMessengerEXT`. Copying and moving are deleted. Its default destructor does not replace the explicit shutdown call.

## Messages

The callback requests verbose, warning, and error severities for general, validation, and performance messages. It forwards them to [[Logger]] and returns `VK_FALSE`, leaving Vulkan execution unchanged. Installation failure produces an error log.

## Scope

The class does not explicitly enable synchronization validation in its instance configuration. Development test runs may request that feature externally. Validation supports the invariants described in [[Synchronization]] and [[Resource Ownership]], but cannot detect every application-logic error, such as allocating two frame slots while only selecting slot zero.

## Source

- [core/src/Graphics/Vulkan/VulkanValidator.h](https://github.com/jeryllah0815/JGameEngine/blob/e027579d0c0cb4d3f9aeb7715ead6ed54f089f8b/core/src/Graphics/Vulkan/VulkanValidator.h)
- [core/src/Graphics/Vulkan/VulkanValidator.cpp](https://github.com/jeryllah0815/JGameEngine/blob/e027579d0c0cb4d3f9aeb7715ead6ed54f089f8b/core/src/Graphics/Vulkan/VulkanValidator.cpp)
