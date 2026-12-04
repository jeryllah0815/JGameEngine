#include "Shader.h"
#include "Renderer.h"
#include "Vulkan/VulkanShader.h"
#include <stdexcept>
namespace Core
{
    Shared<Shader> Shader::Create(const std::string& filepath)
    {
        switch(Renderer::GetAPI())
        {
            case RendererAPI::Vulkan:
                return CreateShared<VulkanShader>(filepath);
            case RendererAPI::None:
            default:
                throw std::runtime_error("Shader: Invalid RendererAPI!");
        }
    }
}