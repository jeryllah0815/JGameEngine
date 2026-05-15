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
            ENGINE_LOG_ERROR("Unsupported Renderer API!");
            exit(-1);
        }
    }
}