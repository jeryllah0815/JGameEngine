#include "pch.h"
#include "VulkanPipeline.h"
#include "VulkanContext.h"
#include "Graphics/Vertex.h"
#include <cstddef> 
#include <fstream>

namespace Core
{
    struct PipelineCreateConfig
    {
        VkPipelineVertexInputStateCreateInfo vertexInput;
        VkPipelineInputAssemblyStateCreateInfo inputAssembly;
        VkPipelineViewportStateCreateInfo viewport;
        VkPipelineRasterizationStateCreateInfo rasterizer;
        VkPipelineMultisampleStateCreateInfo multisampling;
        VkPipelineDepthStencilStateCreateInfo depthStencil;
        VkPipelineColorBlendStateCreateInfo colorBlend;
        VkPipelineDynamicStateCreateInfo dynamicState;
    };
    
    void VulkanPipeline::Init(const std::shared_ptr<VulkanShader>& shaders)
    {
        VkDevice device = VulkanContext::GetDevice()->GetLogicalDevice();
        VulkanSwapChain* swapchain = VulkanContext::GetSwapchain();
        VkExtent2D swapchainExtent = VulkanContext::GetSwapchain()->GetExtent();
        const auto& shaderStages = shaders->GetShaderStages();

        m_PipelineLayout = CreatePipelineLayout(device);
        m_RenderPass = CreateRenderPass(device, swapchain->GetFormat());
        
        auto colorAttachment = ConfigureColorBlendAttachmentState();
        PipelineCreateConfig config{};
        config.vertexInput    = ConfigureVertexInputInfo();
        config.inputAssembly  = ConfigureInputAssemInfo();
        config.viewport       = ConfigureViewportStateInfo(swapchainExtent);
        config.rasterizer     = ConfigureRasterizerInfo();
        config.multisampling  = ConfigureMultiSamplingInfo();
        config.depthStencil   = ConfigureDepthStencilInfo();
        config.colorBlend     = ConfigureColorBlendStateInfo(colorAttachment);
        config.dynamicState   = ConfigureDynamicStateInfo();

        VkGraphicsPipelineCreateInfo pipelineInfo{};
        pipelineInfo.sType = VK_STRUCTURE_TYPE_GRAPHICS_PIPELINE_CREATE_INFO;
        pipelineInfo.stageCount = shaderStages.size();
        pipelineInfo.pStages = shaderStages.data();
        pipelineInfo.pVertexInputState   = &config.vertexInput;
        pipelineInfo.pInputAssemblyState = &config.inputAssembly;
        pipelineInfo.pViewportState      = &config.viewport;
        pipelineInfo.pRasterizationState = &config.rasterizer;
        pipelineInfo.pMultisampleState   = &config.multisampling;
        pipelineInfo.pDepthStencilState  = &config.depthStencil;
        pipelineInfo.pColorBlendState    = &config.colorBlend;
        pipelineInfo.pDynamicState       = &config.dynamicState;
        pipelineInfo.layout = m_PipelineLayout;
        pipelineInfo.renderPass = m_RenderPass;
        pipelineInfo.subpass = 0;
        pipelineInfo.basePipelineHandle = VK_NULL_HANDLE;
        pipelineInfo.basePipelineIndex = -1; 

        if (vkCreateGraphicsPipelines(device, VK_NULL_HANDLE, 1, &pipelineInfo, nullptr, &m_Pipeline) != VK_SUCCESS)
            ENGINE_CORE_ASSERT(false, "Failed to create graphics pipeline!");
    }

    void VulkanPipeline::Shutdown()
    {
        VkDevice device = VulkanContext::GetDevice()->GetLogicalDevice();
        
        vkDestroyPipeline(device, m_Pipeline, nullptr);
        vkDestroyPipelineLayout(device, m_PipelineLayout, nullptr);
        vkDestroyRenderPass(device, m_RenderPass, nullptr);

        m_Pipeline = VK_NULL_HANDLE;
        m_PipelineLayout = VK_NULL_HANDLE;
        m_RenderPass = VK_NULL_HANDLE;
    }

    VkPipelineLayout VulkanPipeline::CreatePipelineLayout(VkDevice device)
    {
        VkPipelineLayoutCreateInfo pipelineLayoutInfo{};
        pipelineLayoutInfo.sType = VK_STRUCTURE_TYPE_PIPELINE_LAYOUT_CREATE_INFO;
        pipelineLayoutInfo.setLayoutCount = 0; // Optional
        pipelineLayoutInfo.pSetLayouts = nullptr; // Optional
        pipelineLayoutInfo.pushConstantRangeCount = 0; // Optional
        pipelineLayoutInfo.pPushConstantRanges = nullptr; // Optional

        VkPipelineLayout layout = VK_NULL_HANDLE;
        if (vkCreatePipelineLayout(device, &pipelineLayoutInfo, nullptr, &layout) != VK_SUCCESS) 
            ENGINE_CORE_ASSERT(false, "Failed to create pipeline layout!");

        return layout;
    }

    VkRenderPass VulkanPipeline::CreateRenderPass(VkDevice device, VkFormat format)
    {
        VkAttachmentDescription colorAttachment{};
        colorAttachment.format = format;
        colorAttachment.samples = VK_SAMPLE_COUNT_1_BIT;
        colorAttachment.loadOp = VK_ATTACHMENT_LOAD_OP_CLEAR;
        colorAttachment.storeOp = VK_ATTACHMENT_STORE_OP_STORE;
        colorAttachment.stencilLoadOp = VK_ATTACHMENT_LOAD_OP_DONT_CARE;
        colorAttachment.stencilStoreOp = VK_ATTACHMENT_STORE_OP_DONT_CARE;
        colorAttachment.initialLayout = VK_IMAGE_LAYOUT_UNDEFINED;
        colorAttachment.finalLayout = VK_IMAGE_LAYOUT_PRESENT_SRC_KHR;

        VkAttachmentReference colorAttachmentRef{};
        colorAttachmentRef.attachment = 0;
        colorAttachmentRef.layout = VK_IMAGE_LAYOUT_COLOR_ATTACHMENT_OPTIMAL;

        VkSubpassDescription subpass{};
        subpass.pipelineBindPoint = VK_PIPELINE_BIND_POINT_GRAPHICS;
        subpass.colorAttachmentCount = 1;
        subpass.pColorAttachments = &colorAttachmentRef;

        VkSubpassDependency dependency{};
        dependency.srcSubpass = VK_SUBPASS_EXTERNAL;
        dependency.dstSubpass = 0;
        dependency.srcStageMask = VK_PIPELINE_STAGE_COLOR_ATTACHMENT_OUTPUT_BIT;
        dependency.srcAccessMask = 0;
        dependency.dstStageMask = VK_PIPELINE_STAGE_COLOR_ATTACHMENT_OUTPUT_BIT;
        dependency.dstAccessMask = VK_ACCESS_COLOR_ATTACHMENT_WRITE_BIT; 

        VkRenderPassCreateInfo renderPassInfo{};
        renderPassInfo.sType = VK_STRUCTURE_TYPE_RENDER_PASS_CREATE_INFO;
        renderPassInfo.attachmentCount = 1;
        renderPassInfo.pAttachments = &colorAttachment;
        renderPassInfo.subpassCount = 1;
        renderPassInfo.pSubpasses = &subpass;
        renderPassInfo.dependencyCount = 1;
        renderPassInfo.pDependencies = &dependency;
        
        VkRenderPass renderPass = VK_NULL_HANDLE;
        if (vkCreateRenderPass(device, &renderPassInfo, nullptr, &renderPass) != VK_SUCCESS) 
            ENGINE_CORE_ASSERT(false, "Failed to create render pass!");

        return renderPass;
    }

    VkPipelineDynamicStateCreateInfo VulkanPipeline::ConfigureDynamicStateInfo()
    {
        

        VkPipelineDynamicStateCreateInfo dynamicState{};
        dynamicState.sType = VK_STRUCTURE_TYPE_PIPELINE_DYNAMIC_STATE_CREATE_INFO;
        dynamicState.dynamicStateCount = m_DynamicStates.size();
        dynamicState.pDynamicStates = m_DynamicStates.data();

        return dynamicState;
    }

    VkPipelineVertexInputStateCreateInfo VulkanPipeline::ConfigureVertexInputInfo()
    {
        m_VertexBindings.binding = 0;
        m_VertexBindings.stride = static_cast<uint32_t>(sizeof(Vertex));
        m_VertexBindings.inputRate = VK_VERTEX_INPUT_RATE_VERTEX;

        m_VertexAttributes[0].binding = 0;
        m_VertexAttributes[0].location = 0;
        m_VertexAttributes[0].format = VK_FORMAT_R32G32_SFLOAT;
        m_VertexAttributes[0].offset = offsetof(Vertex, Position);
        
        m_VertexAttributes[1].binding = 0;
        m_VertexAttributes[1].location = 1;
        m_VertexAttributes[1].format = VK_FORMAT_R32G32B32_SFLOAT;
        m_VertexAttributes[1].offset = offsetof(Vertex, Color);

        VkPipelineVertexInputStateCreateInfo vertexInputInfo{};
        vertexInputInfo.sType = VK_STRUCTURE_TYPE_PIPELINE_VERTEX_INPUT_STATE_CREATE_INFO;
        vertexInputInfo.vertexBindingDescriptionCount = 1;
        vertexInputInfo.pVertexBindingDescriptions = &m_VertexBindings;
        vertexInputInfo.vertexAttributeDescriptionCount = static_cast<uint32_t>(m_VertexAttributes.size());
        vertexInputInfo.pVertexAttributeDescriptions = m_VertexAttributes.data();
        return vertexInputInfo;
    }
    
    VkPipelineInputAssemblyStateCreateInfo VulkanPipeline::ConfigureInputAssemInfo()
    {
        VkPipelineInputAssemblyStateCreateInfo inputAssembly{};
        inputAssembly.sType = VK_STRUCTURE_TYPE_PIPELINE_INPUT_ASSEMBLY_STATE_CREATE_INFO;
        inputAssembly.topology = VK_PRIMITIVE_TOPOLOGY_TRIANGLE_LIST;
        inputAssembly.primitiveRestartEnable = VK_FALSE;

        return inputAssembly;
    }

    VkPipelineViewportStateCreateInfo VulkanPipeline::ConfigureViewportStateInfo(const VkExtent2D& swapchainExtent)
    {
        // Define the viewport
        static VkViewport viewport{};
        viewport.x = 0.0f;
        viewport.y = 0.0f;
        viewport.width = (float)swapchainExtent.width;
        viewport.height = (float)swapchainExtent.height;
        viewport.minDepth = 0.0f;
        viewport.maxDepth = 1.0f;

        // Define the scissor
        static VkRect2D scissor{};
        scissor.offset = {0, 0};
        scissor.extent = swapchainExtent;

        VkPipelineViewportStateCreateInfo viewportState{};
        viewportState.sType = VK_STRUCTURE_TYPE_PIPELINE_VIEWPORT_STATE_CREATE_INFO;
        viewportState.viewportCount = 1;
        viewportState.pViewports = &viewport;
        viewportState.scissorCount = 1;
        viewportState.pScissors = &scissor;

        return viewportState;
    }

    VkPipelineRasterizationStateCreateInfo VulkanPipeline::ConfigureRasterizerInfo()
    {
        VkPipelineRasterizationStateCreateInfo rasterizer{};
        rasterizer.sType = VK_STRUCTURE_TYPE_PIPELINE_RASTERIZATION_STATE_CREATE_INFO;
        rasterizer.depthClampEnable = VK_FALSE;
        rasterizer.rasterizerDiscardEnable = VK_FALSE;
        rasterizer.polygonMode = VK_POLYGON_MODE_FILL;
        rasterizer.lineWidth = 1.0f;
        rasterizer.cullMode = VK_CULL_MODE_BACK_BIT;
        rasterizer.frontFace = VK_FRONT_FACE_CLOCKWISE;
        rasterizer.depthBiasEnable = VK_FALSE;
        rasterizer.depthBiasConstantFactor = 0.0f;
        rasterizer.depthBiasClamp = 0.0f;
        rasterizer.depthBiasSlopeFactor = 0.0f; 

        return rasterizer;
    }

    VkPipelineMultisampleStateCreateInfo VulkanPipeline::ConfigureMultiSamplingInfo()
    {
        VkPipelineMultisampleStateCreateInfo multisampling{};
        multisampling.sType = VK_STRUCTURE_TYPE_PIPELINE_MULTISAMPLE_STATE_CREATE_INFO;
        multisampling.sampleShadingEnable = VK_FALSE;
        multisampling.rasterizationSamples = VK_SAMPLE_COUNT_1_BIT;
        multisampling.minSampleShading = 1.0f;
        multisampling.pSampleMask = nullptr;
        multisampling.alphaToCoverageEnable = VK_FALSE;
        multisampling.alphaToOneEnable = VK_FALSE;
        return multisampling;
    }

    VkPipelineDepthStencilStateCreateInfo VulkanPipeline::ConfigureDepthStencilInfo()
    {
        return {};
    }
    
    VkPipelineColorBlendAttachmentState VulkanPipeline::ConfigureColorBlendAttachmentState()
    {
        VkPipelineColorBlendAttachmentState colorBlendAttachment{};
        colorBlendAttachment.colorWriteMask = VK_COLOR_COMPONENT_R_BIT | VK_COLOR_COMPONENT_G_BIT |
                                              VK_COLOR_COMPONENT_B_BIT | VK_COLOR_COMPONENT_A_BIT;
        colorBlendAttachment.blendEnable = VK_FALSE;
        colorBlendAttachment.srcColorBlendFactor = VK_BLEND_FACTOR_ONE;
        colorBlendAttachment.dstColorBlendFactor = VK_BLEND_FACTOR_ZERO;
        colorBlendAttachment.colorBlendOp = VK_BLEND_OP_ADD;
        colorBlendAttachment.srcAlphaBlendFactor = VK_BLEND_FACTOR_ONE;
        colorBlendAttachment.dstAlphaBlendFactor = VK_BLEND_FACTOR_ZERO;
        colorBlendAttachment.alphaBlendOp = VK_BLEND_OP_ADD;

        return colorBlendAttachment;
    }

    VkPipelineColorBlendStateCreateInfo VulkanPipeline::ConfigureColorBlendStateInfo(const VkPipelineColorBlendAttachmentState& colorblendAttachment)
    {
        VkPipelineColorBlendStateCreateInfo colorBlending{};
        colorBlending.sType = VK_STRUCTURE_TYPE_PIPELINE_COLOR_BLEND_STATE_CREATE_INFO;
        colorBlending.logicOpEnable = VK_FALSE;
        colorBlending.logicOp = VK_LOGIC_OP_COPY;
        colorBlending.attachmentCount = 1;
        colorBlending.pAttachments = &colorblendAttachment;
        colorBlending.blendConstants[0] = 0.0f; 
        colorBlending.blendConstants[1] = 0.0f; 
        colorBlending.blendConstants[2] = 0.0f; 
        colorBlending.blendConstants[3] = 0.0f; 
        return colorBlending;
    }
}