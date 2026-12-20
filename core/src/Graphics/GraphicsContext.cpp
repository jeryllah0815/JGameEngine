#include "pch.h"
#include "GraphicsContext.h"
#include "Renderer.h"
#include "Vulkan/VulkanContext.h"
#include <stdexcept>

namespace Core
{
    Unique<GraphicsContext> GraphicsContext::Create()
    {
        switch (Renderer::GetAPI())
        {
        case RendererAPI::Vulkan:
            return CreateUnique<VulkanContext>();
        default:
            throw std::runtime_error("Unsupported Renderer API!");
        }
    }
}
