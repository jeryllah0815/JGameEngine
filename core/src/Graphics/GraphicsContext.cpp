#include "pch.h"
#include "GraphicsContext.h"
#include "Renderer.h"
#include "Vulkan/VulkanContext.h"

namespace Core
{
    Unique<GraphicsContext> GraphicsContext::Create()
    {
        switch (Renderer::GetAPI())
        {
        case RendererAPI::Vulkan:
            return CreateUnique<VulkanContext>();
        default:
            ENGINE_CORE_ASSERT(false, "Unsupported Renderer API!");
        }
    }
}