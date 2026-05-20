#include "pch.h"
#include <fstream>
#include "VulkanShader.h"
#include "VulkanContext.h"
namespace Core
{
    static VkShaderStageFlagBits ShaderStageToVulkan(shaderc_shader_kind kind)
    {
        switch (kind)
        {
            case shaderc_glsl_vertex_shader:   return VK_SHADER_STAGE_VERTEX_BIT;
            case shaderc_glsl_fragment_shader: return VK_SHADER_STAGE_FRAGMENT_BIT;
            default: return VK_SHADER_STAGE_ALL;
        }
    }

    VulkanShader::VulkanShader(const std::string& filepath)
    {
        auto lastSlash = filepath.find_last_of("/\\");
        lastSlash = lastSlash == std::string::npos ? 0 : lastSlash + 1;
        auto lastDot = filepath.rfind('.');
        auto count = lastDot == std::string::npos ? filepath.size() - lastSlash : lastDot - lastSlash;
        m_Name = filepath.substr(lastSlash, count);

        std::string source = ReadFile(filepath);
        auto shaderSources = PreProcess(source);
        CompileOrCacheSPIRV(shaderSources);
    }

    VulkanShader::~VulkanShader()
    {
        VkDevice logicalDevice = VulkanContext::GetDevice()->GetLogicalDevice();
        for (auto&& [kind, module] : m_ShaderModules)
        {
            vkDestroyShaderModule(logicalDevice, module, nullptr);
        }
    }
    void VulkanShader::Bind() const
    {

    }

    void VulkanShader::Unbind() const
    {

    }

    //Parses a single file into .vert and .frag based on #type token
    std::unordered_map<shaderc_shader_kind, std::string> VulkanShader::PreProcess(const std::string& source)
    {
        std::unordered_map<shaderc_shader_kind, std::string> shaderSources;

        const char* typeToken = "#type";
        size_t typeTokenLength = strlen(typeToken);
        size_t pos = source.find(typeToken, 0);
        while (pos != std::string::npos)
        {
            size_t eol = source.find_first_of("\r\n", pos);
            size_t begin = pos + typeTokenLength + 1;
            std::string type = source.substr(begin, eol - begin);

            shaderc_shader_kind kind;
            if (type == "vertex")
                kind = shaderc_glsl_vertex_shader;
            else if (type == "fragment" || type == "pixel") 
                kind = shaderc_glsl_fragment_shader;
            else
            {
                ENGINE_LOG_ERROR("Unknown shader type: {0}", type); 
                exit(-1); 
            }

            size_t nextLinePos = source.find_first_not_of("\r\n", eol);
            pos = source.find(typeToken, nextLinePos);

            shaderSources[kind] = (pos == std::string::npos) ? source.substr(nextLinePos) : source.substr(nextLinePos, pos - nextLinePos);
        }

        return shaderSources;
    }

    void VulkanShader::CompileOrCacheSPIRV(const std::unordered_map<shaderc_shader_kind, std::string>& shaderSources)
    {
        shaderc::Compiler compiler;
        shaderc::CompileOptions options;
        options.SetTargetEnvironment(shaderc_target_env_vulkan, shaderc_env_version_vulkan_1_0);
        options.SetOptimizationLevel(shaderc_optimization_level_performance);

        std::unordered_map<shaderc_shader_kind, std::vector<uint32_t>> spirvData;

        for (auto&& [kind, source] : shaderSources)
        {
            shaderc::SpvCompilationResult module = compiler.CompileGlslToSpv(source, kind, m_FilePath.c_str(), options);

            if (module.GetCompilationStatus() != shaderc_compilation_status_success)
            {
                ENGINE_LOG_ERROR("Shader Compilation Error in {0}:\n{1}", m_FilePath, module.GetErrorMessage());
                exit(-1);
            }

            spirvData[kind] = std::vector<uint32_t>(module.cbegin(), module.cend());
        }

        CreateShaderModules(spirvData);
    }

    void VulkanShader::CreateShaderModules(const std::unordered_map<shaderc_shader_kind, std::vector<uint32_t>>& spirvData)
    {
        VkDevice logicalDevice = VulkanContext::GetDevice()->GetLogicalDevice();
        m_ShaderStages.clear();
        
        for (auto&& [kind, source] : spirvData)
        {
            VkShaderModuleCreateInfo createInfo{};
            createInfo.sType = VK_STRUCTURE_TYPE_SHADER_MODULE_CREATE_INFO;
            createInfo.codeSize = source.size() * sizeof(uint32_t);
            createInfo.pCode = source.data();

            VkShaderModule shaderModule;
            if (vkCreateShaderModule(logicalDevice, &createInfo, nullptr, &shaderModule) != VK_SUCCESS) 
            {
                ENGINE_LOG_ERROR("failed to create shader module!");
                exit(-1);
            }

            m_ShaderModules[kind] = shaderModule;

            VkPipelineShaderStageCreateInfo stageInfo{};
            stageInfo.sType = VK_STRUCTURE_TYPE_PIPELINE_SHADER_STAGE_CREATE_INFO;
            stageInfo.stage = ShaderStageToVulkan(kind);
            stageInfo.module = shaderModule;
            stageInfo.pName = "main";

            m_ShaderStages.push_back(stageInfo);
        }

    }

    std::string VulkanShader::ReadFile(const std::string& filepath)
    {
        std::string res;
        std::ifstream in(filepath, std::ios::in | std::ios::binary);

        if (in)
        {
            in.seekg(0, std::ios::end);
            size_t size = in.tellg();
            if (size != -1)
            {
                res.resize(size);
                in.seekg(0, std::ios::beg);
                in.read(&res[0], size);
            }
            else
            {
                ENGINE_LOG_ERROR("Could not read from file '{0}'", filepath);
            }
        }
        else
        {
            ENGINE_LOG_ERROR("Could not open file '{0}'", filepath);
        }
        return res;
    }
}