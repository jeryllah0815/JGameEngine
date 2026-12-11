---
type: class
status: implemented
subsystem: vulkan
source_commit: e66743dfb552497bbb4e1f706721a7772c691171
tags:
  - vulkan
  - reference
---

# VulkanValidator

## Responsibility and interface

`Core::VulkanValidator` configures Vulkan validation and manages a debug messenger for [[VulkanContext]]. `PopulateExtsAndLayers` adds `VK_LAYER_KHRONOS_validation` and `VK_EXT_debug_utils` when validation is enabled. `PopulateDebugMessengerCreateInfo` attaches messenger settings to instance creation so creation-time messages can be reported too.

Validation is enabled when `NDEBUG` is absent. Missing requested validation-layer support triggers [[Assertions]]. `InitializeDebugMessenger(instance)` installs the runtime messenger; `ShutdownDebugMessenger(instance)` destroys it before instance destruction. The class borrows the instance passed to these operations and owns its `VkDebugUtilsMessengerEXT`. Copying and moving are deleted; its default destructor does not replace the explicit shutdown call.

## Messages

The callback requests verbose, warning, and error severities for general, validation, and performance messages. It forwards them to [[Logger]] and returns `VK_FALSE`, leaving Vulkan execution unchanged. Failure to install the runtime messenger is logged rather than asserted.

## Scope

The class does not explicitly enable synchronization validation in its instance configuration. Development test runs may request that feature externally. Validation supports the invariants described in [[Synchronization]] and [[Resource Ownership]], but cannot detect every application-logic error, such as allocating two frame slots while only selecting slot zero.

## Source

- Header: `core/src/Graphics/Vulkan/VulkanValidator.h` ([pinned source](https://github.com/jeryllah0815/JGameEngine/blob/e66743dfb552497bbb4e1f706721a7772c691171/core/src/Graphics/Vulkan/VulkanValidator.h)).
- Implementation: `core/src/Graphics/Vulkan/VulkanValidator.cpp` ([pinned source](https://github.com/jeryllah0815/JGameEngine/blob/e66743dfb552497bbb4e1f706721a7772c691171/core/src/Graphics/Vulkan/VulkanValidator.cpp)).
