#pragma once
#include <vector>
#include <string>
#include <unordered_map>
#include <volk.h>
#include <shaderc/shaderc.hpp>
    
#include "Core/base.h"
#include "Graphics/Shader.h"
#include "VulkanDevice.h"

namespace Core
{
    class VulkanShader : public Shader
    {   
    public:
        VulkanShader(VkDevice device, const std::string& filepath);
        ~VulkanShader() override;
        void Bind() const override;
        void Unbind() const override;

        const std::string& GetName() const override { return m_Name; }
        const std::vector<VkPipelineShaderStageCreateInfo>& GetShaderStages() const { return m_ShaderStages; }

        VulkanShader(const VulkanShader&) = delete;
        VulkanShader& operator=(const VulkanShader&) = delete;
        VulkanShader(VulkanShader&&) = delete;
        VulkanShader& operator=(VulkanShader&&) = delete;
    private:
        std::string ReadFile(const std::string& filepath);
        std::unordered_map<shaderc_shader_kind, std::string> PreProcess(const std::string& source);
        void CompileOrCacheSPIRV(const std::unordered_map<shaderc_shader_kind, std::string>& shaderSources);
        void CreateShaderModules(const std::unordered_map<shaderc_shader_kind, std::vector<uint32_t>>& spirvData);
    private:
        VkDevice m_Device = VK_NULL_HANDLE;
        std::string m_Name;
        std::string m_FilePath;

        std::unordered_map<shaderc_shader_kind, VkShaderModule> m_ShaderModules;
        std::vector<VkPipelineShaderStageCreateInfo> m_ShaderStages;
    };
}