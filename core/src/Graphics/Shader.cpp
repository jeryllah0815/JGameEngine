#include "Shader.h"
#include "Renderer.h"
#include "Vulkan/VulkanShader.h"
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
            {
                ENGINE_LOG_ERROR("Shader: Invalid RendererAPI!");
                exit(-1);   
            }
        }
    }
}