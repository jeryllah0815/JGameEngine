#pragma once
#include <volk.h>
#include <array>
#include <vector>

#include "Core/base.h"
#include "VulkanShader.h"

namespace Core
{
    class VulkanPipeline
    {
    public:
        VulkanPipeline() = default;
        ~VulkanPipeline() = default;

        void Init(
            VkDevice device,
            VkFormat colorFormat, 
            VkFormat depthFormat, 
            VkSampleCountFlagBits samples,
            const VulkanShader& shaders,
            VkImageLayout finalColorLayout = VK_IMAGE_LAYOUT_PRESENT_SRC_KHR);
        void Shutdown();

        VkRenderPass GetRenderPass() const { return m_RenderPass; }
        VkPipeline GetHandle() const { return m_Pipeline; }
        VkDescriptorSetLayout GetCameraDescriptorSetLayout() const { return m_DescriptorSetLayout; }
        VkDescriptorSetLayout GetTextureDescriptorSetLayout() const { return m_TextureDescriptorSetLayout; }
        VkPipelineLayout GetPipelineLayout() const { return m_PipelineLayout; }

        VulkanPipeline(const VulkanPipeline&) = delete;
        VulkanPipeline& operator=(const VulkanPipeline&) = delete;
        VulkanPipeline(VulkanPipeline&&) = delete;
        VulkanPipeline& operator=(VulkanPipeline&&) = delete;

    private:
        VkPipelineLayout CreatePipelineLayout(VkDevice device);
        VkRenderPass CreateRenderPass(
            VkDevice device, 
            VkFormat colorFormat, 
            VkFormat depthFormat,
            VkImageLayout finalColorLayout);

        VkPipelineDynamicStateCreateInfo ConfigureDynamicStateInfo();
        VkPipelineVertexInputStateCreateInfo ConfigureVertexInputInfo();
        VkPipelineInputAssemblyStateCreateInfo ConfigureInputAssemInfo();
        VkPipelineViewportStateCreateInfo ConfigureViewportStateInfo();
        VkPipelineRasterizationStateCreateInfo ConfigureRasterizerInfo();
        VkPipelineMultisampleStateCreateInfo ConfigureMultiSamplingInfo();
        VkPipelineDepthStencilStateCreateInfo ConfigureDepthStencilInfo();
        VkPipelineColorBlendAttachmentState ConfigureColorBlendAttachmentState();
        VkPipelineColorBlendStateCreateInfo ConfigureColorBlendStateInfo(const VkPipelineColorBlendAttachmentState& colorblendAttachment);
        
    private:
        VkDevice m_Device = VK_NULL_HANDLE;

        VkPipeline m_Pipeline = VK_NULL_HANDLE;
        VkPipelineLayout m_PipelineLayout = VK_NULL_HANDLE;
        VkRenderPass m_RenderPass = VK_NULL_HANDLE;

        VkDescriptorSetLayout m_DescriptorSetLayout = VK_NULL_HANDLE;    
        VkDescriptorSetLayout m_TextureDescriptorSetLayout = VK_NULL_HANDLE;

        std::vector<VkDynamicState> m_DynamicStates = { 
            VK_DYNAMIC_STATE_VIEWPORT, 
            VK_DYNAMIC_STATE_SCISSOR 
        };

        VkVertexInputBindingDescription m_VertexBindings{};
        std::array<VkVertexInputAttributeDescription, 5> m_VertexAttributes;  
        
        VkSampleCountFlagBits m_Samples = VK_SAMPLE_COUNT_1_BIT;
    };
}