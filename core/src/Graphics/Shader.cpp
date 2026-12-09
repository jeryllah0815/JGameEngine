#include "Shader.h"
#include "Renderer.h"
#include <stdexcept>
#include "Vulkan/VulkanShader.h"
#include "Vulkan/VulkanContext.h"
#include "Debug/Assert.h"
namespace Core
{
    Shared<Shader> Shader::Create(const std::string& filepath)
    {
        switch(Renderer::GetAPI())
        {
            case RendererAPI::Vulkan:
            {
                auto* device = VulkanContext::GetDevice();
                ENGINE_CORE_ASSERT(device != nullptr, "Shader creation requires an active Vulkan Context!");

                return CreateShared<VulkanShader>(device->GetLogicalDevice(), filepath);
            }
            case RendererAPI::None:
            default:
                ENGINE_CORE_ASSERT(false, "Shader: Invalid RendererAPI!");
        }
    }
}