#include "pch.h"
#include "Framebuffer.h"
#include "Graphics/Renderer.h"
#include "Vulkan/VulkanFramebuffer.h"
namespace Core
{
    // Shared<Framebuffer> Framebuffer::Create(const FramebufferSpecification& spec)
    // {
    //     switch(Renderer::GetAPI())
    //     {
    //         case RendererAPI::Vulkan:
    //         {
    //             //return CreateShared<VulkanFramebuffer>(spec);
    //         }
    //         case RendererAPI::None:
    //         default:
    //         {
    //             ENGINE_CORE_ASSERT(false, "Invalid RendererAPI!");
    //             return nullptr;
    //         }
    //     }
    // }
}