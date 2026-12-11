---
type: namespace
status: implemented
subsystem: vulkan
source_commit: e66743dfb552497bbb4e1f706721a7772c691171
tags:
  - vulkan
  - reference
---

# Vulkan Utility

## Responsibility and interface

`Core::Vulkan::Utility` is a namespace of Vulkan helper functions, not a class or singleton. It currently exposes `CopyBuffer(device, source, destination, size, destinationStage, destinationAccess)`. The function borrows [[VulkanDevice]] and source/destination buffer handles. It owns no persistent engine resources.

## Copy flow

1. Require a nonzero copy size and find the graphics queue family.
2. Create a temporary [[VulkanCommandBuffer]] and begin one-time recording.
3. Record `vkCmdCopyBuffer` with zero source/destination offsets.
4. Add a buffer barrier from transfer writes to the supplied destination stage/access.
5. End, submit on the graphics queue, and wait for that queue to become idle.

Vertex uploads pass `VERTEX_INPUT` plus `VERTEX_ATTRIBUTE_READ`; index uploads pass `VERTEX_INPUT` plus `INDEX_READ`. See [[Buffer Upload Flow]]. The memory dependency makes transferred bytes available to their subsequent GPU reader; the idle wait permits staging memory and temporary command resources to be destroyed safely.

## Limits

This is a synchronous initialization helper. Waiting for the entire graphics queue on each call is unsuitable for continuous asset streaming. It does not perform range validation against [[VulkanBuffer]] sizes, queue-family ownership transfers, asynchronous upload scheduling, image copies, or image layout transitions. [[Planned VulkanImage]] will require additional image-upload operations before textures can be sampled.

## Source

- Header: `core/src/Graphics/Vulkan/VulkanUtility.h` ([pinned source](https://github.com/jeryllah0815/JGameEngine/blob/e66743dfb552497bbb4e1f706721a7772c691171/core/src/Graphics/Vulkan/VulkanUtility.h)).
- Implementation: `core/src/Graphics/Vulkan/VulkanUtility.cpp` ([pinned source](https://github.com/jeryllah0815/JGameEngine/blob/e66743dfb552497bbb4e1f706721a7772c691171/core/src/Graphics/Vulkan/VulkanUtility.cpp)).
