#include "pch.h"
#include "VulkanPipeline.h"

#include <cstddef> 
#include <fstream>

#include "Graphics/Vertex.h"
#include "Math/Math.h"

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
    
    void VulkanPipeline::Init(
        VkDevice device, 
        VkFormat colorFormat, 
        VkFormat depthFormat, 
        VkSampleCountFlagBits samples,
        const VulkanShader& shaders,
        VkImageLayout finalColorLayout)
    {
        ENGINE_CORE_ASSERT(device != VK_NULL_HANDLE, "Pipeline requires a valid device!");
        ENGINE_CORE_ASSERT(
            m_Pipeline == VK_NULL_HANDLE &&
            m_PipelineLayout == VK_NULL_HANDLE &&
            m_RenderPass == VK_NULL_HANDLE &&
            m_DescriptorSetLayout == VK_NULL_HANDLE &&
            m_TextureDescriptorSetLayout == VK_NULL_HANDLE,
            "Shutdown the existing pipeline before initializing!");
        
        m_Device = device;
        m_Samples = samples;

        VkDescriptorSetLayoutBinding uniformBinding{};
        uniformBinding.binding = 0;
        uniformBinding.descriptorType = VK_DESCRIPTOR_TYPE_UNIFORM_BUFFER;
        uniformBinding.descriptorCount = 1;
        uniformBinding.stageFlags = VK_SHADER_STAGE_VERTEX_BIT | VK_SHADER_STAGE_FRAGMENT_BIT;
        
        VkDescriptorSetLayoutBinding textureBinding{};
        textureBinding.binding = 0;
        textureBinding.descriptorType = VK_DESCRIPTOR_TYPE_COMBINED_IMAGE_SAMPLER;
        textureBinding.descriptorCount = 1;
        textureBinding.stageFlags = VK_SHADER_STAGE_FRAGMENT_BIT;

        VkDescriptorSetLayoutCreateInfo descriptorLayoutInfo{};
        descriptorLayoutInfo.sType = VK_STRUCTURE_TYPE_DESCRIPTOR_SET_LAYOUT_CREATE_INFO;
        descriptorLayoutInfo.bindingCount = 1;
        
        descriptorLayoutInfo.pBindings = &uniformBinding;
        VkResult result = vkCreateDescriptorSetLayout(device, &descriptorLayoutInfo, nullptr, &m_DescriptorSetLayout);
        ENGINE_CORE_ASSERT(result == VK_SUCCESS, "Failed to create camera descriptor set layout!");
        
        std::array<VkDescriptorSetLayoutBinding, 2> textureBindings {
            textureBinding,
            textureBinding
        };
        textureBindings[1].binding = 1;

        descriptorLayoutInfo.bindingCount = static_cast<uint32_t>(textureBindings.size());
        descriptorLayoutInfo.pBindings = textureBindings.data();
        result = vkCreateDescriptorSetLayout(device, &descriptorLayoutInfo, nullptr, &m_TextureDescriptorSetLayout);
        ENGINE_CORE_ASSERT(result == VK_SUCCESS, "Failed to create texture descriptor set layout!");

        const auto& shaderStages = shaders.GetShaderStages();

        m_PipelineLayout = CreatePipelineLayout(device);
        m_RenderPass = CreateRenderPass(device, colorFormat, depthFormat, finalColorLayout);
        
        auto colorAttachment = ConfigureColorBlendAttachmentState();
        PipelineCreateConfig config{};
        config.vertexInput    = ConfigureVertexInputInfo();
        config.inputAssembly  = ConfigureInputAssemInfo();
        config.viewport       = ConfigureViewportStateInfo();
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

        result = vkCreateGraphicsPipelines(device, VK_NULL_HANDLE, 1, &pipelineInfo, nullptr, &m_Pipeline);
        ENGINE_CORE_ASSERT(result == VK_SUCCESS, "Failed to create graphics pipeline!");
    }

    void VulkanPipeline::Shutdown()
    {   
        if (m_Device == VK_NULL_HANDLE)
            return;
        
        vkDestroyPipeline(m_Device, m_Pipeline, nullptr);
        vkDestroyPipelineLayout(m_Device, m_PipelineLayout, nullptr);
        vkDestroyDescriptorSetLayout(m_Device, m_DescriptorSetLayout, nullptr);
        vkDestroyDescriptorSetLayout(m_Device, m_TextureDescriptorSetLayout, nullptr);
        vkDestroyRenderPass(m_Device, m_RenderPass, nullptr);

        m_Pipeline = VK_NULL_HANDLE;
        m_PipelineLayout = VK_NULL_HANDLE;
        m_DescriptorSetLayout = VK_NULL_HANDLE;
        m_TextureDescriptorSetLayout = VK_NULL_HANDLE;
        m_RenderPass = VK_NULL_HANDLE;
        m_Device = VK_NULL_HANDLE;

        m_Samples = VK_SAMPLE_COUNT_1_BIT;
    }

    VkPipelineLayout VulkanPipeline::CreatePipelineLayout(VkDevice device)
    {
        static_assert(sizeof(Math::Mat4) == 64);

        VkPushConstantRange modelRange{};
        modelRange.stageFlags = VK_SHADER_STAGE_VERTEX_BIT;
        modelRange.offset = 0;
        modelRange.size = static_cast<uint32_t>(sizeof(Math::Mat4));

        static_assert(sizeof(Math::Vec4) == 16);
        VkPushConstantRange materialRange{};
        materialRange.stageFlags = VK_SHADER_STAGE_FRAGMENT_BIT;
        materialRange.offset = static_cast<uint32_t>(sizeof(Math::Mat4));
        materialRange.size = static_cast<uint32_t>(sizeof(Math::Vec4));
        
        const std::array<VkPushConstantRange, 2> pushConstantRanges = {
            modelRange,
            materialRange
        };

        const std::array<VkDescriptorSetLayout, 2> setLayouts = {
            m_DescriptorSetLayout,
            m_TextureDescriptorSetLayout
        };

        VkPipelineLayoutCreateInfo pipelineLayoutInfo{};
        pipelineLayoutInfo.sType = VK_STRUCTURE_TYPE_PIPELINE_LAYOUT_CREATE_INFO;
        pipelineLayoutInfo.setLayoutCount = static_cast<uint32_t>(setLayouts.size()); 
        pipelineLayoutInfo.pSetLayouts = setLayouts.data();
        pipelineLayoutInfo.pushConstantRangeCount = static_cast<uint32_t>(pushConstantRanges.size());
        pipelineLayoutInfo.pPushConstantRanges = pushConstantRanges.data();

        VkPipelineLayout layout = VK_NULL_HANDLE;
        if (vkCreatePipelineLayout(device, &pipelineLayoutInfo, nullptr, &layout) != VK_SUCCESS) 
            ENGINE_CORE_ASSERT(false, "Failed to create pipeline layout!");

        return layout;
    }

    VkRenderPass VulkanPipeline::CreateRenderPass(
        VkDevice device, 
        VkFormat colorFormat, 
        VkFormat depthFormat,
        VkImageLayout finalColorLayout)
    {
        const bool multisampled = m_Samples != VK_SAMPLE_COUNT_1_BIT;

        VkAttachmentDescription colorAttachment{};
        colorAttachment.format = colorFormat;
        colorAttachment.samples = m_Samples;
        colorAttachment.loadOp = VK_ATTACHMENT_LOAD_OP_CLEAR;
        colorAttachment.storeOp = multisampled ? VK_ATTACHMENT_STORE_OP_DONT_CARE : VK_ATTACHMENT_STORE_OP_STORE;
        colorAttachment.stencilLoadOp = VK_ATTACHMENT_LOAD_OP_DONT_CARE;
        colorAttachment.stencilStoreOp = VK_ATTACHMENT_STORE_OP_DONT_CARE;
        colorAttachment.initialLayout = VK_IMAGE_LAYOUT_UNDEFINED;
        colorAttachment.finalLayout = multisampled ? VK_IMAGE_LAYOUT_COLOR_ATTACHMENT_OPTIMAL : finalColorLayout;

        VkAttachmentReference colorAttachmentRef{};
        colorAttachmentRef.attachment = 0;
        colorAttachmentRef.layout = VK_IMAGE_LAYOUT_COLOR_ATTACHMENT_OPTIMAL;

        VkAttachmentDescription depthAttachment{};
        depthAttachment.format = depthFormat;
        depthAttachment.samples = m_Samples;
        depthAttachment.loadOp = VK_ATTACHMENT_LOAD_OP_CLEAR;
        depthAttachment.storeOp = VK_ATTACHMENT_STORE_OP_DONT_CARE;
        depthAttachment.stencilLoadOp = VK_ATTACHMENT_LOAD_OP_DONT_CARE;
        depthAttachment.stencilStoreOp = VK_ATTACHMENT_STORE_OP_DONT_CARE;
        depthAttachment.initialLayout = VK_IMAGE_LAYOUT_UNDEFINED;
        depthAttachment.finalLayout = VK_IMAGE_LAYOUT_DEPTH_STENCIL_ATTACHMENT_OPTIMAL;

        VkAttachmentReference depthAttachmentRef{};
        depthAttachmentRef.attachment = 1;
        depthAttachmentRef.layout = VK_IMAGE_LAYOUT_DEPTH_STENCIL_ATTACHMENT_OPTIMAL;

        VkAttachmentDescription resolveAttachment{};
        resolveAttachment.format = colorFormat;
        resolveAttachment.samples = VK_SAMPLE_COUNT_1_BIT;
        resolveAttachment.loadOp = VK_ATTACHMENT_LOAD_OP_DONT_CARE;
        resolveAttachment.storeOp = VK_ATTACHMENT_STORE_OP_STORE;
        resolveAttachment.stencilLoadOp = VK_ATTACHMENT_LOAD_OP_DONT_CARE;
        resolveAttachment.stencilStoreOp = VK_ATTACHMENT_STORE_OP_DONT_CARE;
        resolveAttachment.initialLayout = VK_IMAGE_LAYOUT_UNDEFINED;
        resolveAttachment.finalLayout = finalColorLayout;

        VkAttachmentReference resolveAttachmentRef{};
        resolveAttachmentRef.attachment = 2;
        resolveAttachmentRef.layout = VK_IMAGE_LAYOUT_COLOR_ATTACHMENT_OPTIMAL;

        VkSubpassDescription subpass{};
        subpass.pipelineBindPoint = VK_PIPELINE_BIND_POINT_GRAPHICS;
        subpass.colorAttachmentCount = 1;
        subpass.pColorAttachments = &colorAttachmentRef;
        subpass.pDepthStencilAttachment = &depthAttachmentRef;
        subpass.pResolveAttachments = multisampled ? &resolveAttachmentRef : nullptr;

        const VkPipelineStageFlags attachmentStages = 
            VK_PIPELINE_STAGE_COLOR_ATTACHMENT_OUTPUT_BIT |
            VK_PIPELINE_STAGE_EARLY_FRAGMENT_TESTS_BIT |
            VK_PIPELINE_STAGE_LATE_FRAGMENT_TESTS_BIT;

        const std::array<VkAttachmentDescription, 3> attachments = {
            colorAttachment,
            depthAttachment,
            resolveAttachment
        };

        VkSubpassDependency dependency{};
        dependency.srcSubpass = VK_SUBPASS_EXTERNAL;
        dependency.dstSubpass = 0;
        dependency.srcStageMask = attachmentStages;
        dependency.dstStageMask = attachmentStages;

        dependency.srcAccessMask = 
            VK_ACCESS_COLOR_ATTACHMENT_WRITE_BIT |
            VK_ACCESS_DEPTH_STENCIL_ATTACHMENT_WRITE_BIT;
        dependency.dstAccessMask = 
            VK_ACCESS_COLOR_ATTACHMENT_WRITE_BIT |
            VK_ACCESS_DEPTH_STENCIL_ATTACHMENT_READ_BIT |
            VK_ACCESS_DEPTH_STENCIL_ATTACHMENT_WRITE_BIT;

        const bool sampledOutput = finalColorLayout == VK_IMAGE_LAYOUT_SHADER_READ_ONLY_OPTIMAL;
    
        std::array<VkSubpassDependency, 2> dependencies{};
        dependencies[0] = dependency;
        
        if (sampledOutput)
        {
            auto& outputDependency = dependencies[1];
            outputDependency.srcSubpass = 0;
            outputDependency.dstSubpass = VK_SUBPASS_EXTERNAL;

            outputDependency.srcStageMask = VK_PIPELINE_STAGE_COLOR_ATTACHMENT_OUTPUT_BIT;
            outputDependency.dstStageMask = VK_PIPELINE_STAGE_FRAGMENT_SHADER_BIT;
            outputDependency.srcAccessMask = VK_ACCESS_COLOR_ATTACHMENT_WRITE_BIT;
            outputDependency.dstAccessMask = VK_ACCESS_SHADER_READ_BIT;
        }

        VkRenderPassCreateInfo renderPassInfo{};
        renderPassInfo.sType = VK_STRUCTURE_TYPE_RENDER_PASS_CREATE_INFO;
        renderPassInfo.attachmentCount = multisampled ? 3u : 2u;
        renderPassInfo.pAttachments = attachments.data();
        renderPassInfo.subpassCount = 1;
        renderPassInfo.pSubpasses = &subpass;
        renderPassInfo.dependencyCount = sampledOutput ? 2u : 1u;
        renderPassInfo.pDependencies = dependencies.data();
        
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
        m_VertexAttributes[0].format = VK_FORMAT_R32G32B32_SFLOAT;
        m_VertexAttributes[0].offset = offsetof(Vertex, Position);
        
        m_VertexAttributes[1].binding = 0;
        m_VertexAttributes[1].location = 1;
        m_VertexAttributes[1].format = VK_FORMAT_R32G32B32_SFLOAT;
        m_VertexAttributes[1].offset = offsetof(Vertex, Color);

        m_VertexAttributes[2].binding = 0;
        m_VertexAttributes[2].location = 2;
        m_VertexAttributes[2].format = VK_FORMAT_R32G32_SFLOAT;
        m_VertexAttributes[2].offset = offsetof(Vertex, TexCoord);

        m_VertexAttributes[3].binding = 0;
        m_VertexAttributes[3].location = 3;
        m_VertexAttributes[3].format = VK_FORMAT_R32G32B32_SFLOAT;
        m_VertexAttributes[3].offset = offsetof(Vertex, Normal);

        m_VertexAttributes[4].binding = 0;
        m_VertexAttributes[4].location = 4;
        m_VertexAttributes[4].format = VK_FORMAT_R32G32B32A32_SFLOAT;
        m_VertexAttributes[4].offset = offsetof(Vertex, Tangent);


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

    VkPipelineViewportStateCreateInfo VulkanPipeline::ConfigureViewportStateInfo()
    {
        VkPipelineViewportStateCreateInfo viewportState{};
        viewportState.sType = VK_STRUCTURE_TYPE_PIPELINE_VIEWPORT_STATE_CREATE_INFO;
        viewportState.viewportCount = 1;
        viewportState.scissorCount = 1;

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
        rasterizer.frontFace = VK_FRONT_FACE_COUNTER_CLOCKWISE;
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
        multisampling.rasterizationSamples = m_Samples;
        multisampling.minSampleShading = 1.0f;
        multisampling.pSampleMask = nullptr;
        multisampling.alphaToCoverageEnable = VK_FALSE;
        multisampling.alphaToOneEnable = VK_FALSE;
        return multisampling;
    }

    VkPipelineDepthStencilStateCreateInfo VulkanPipeline::ConfigureDepthStencilInfo()
    {
        VkPipelineDepthStencilStateCreateInfo info{};
        info.sType = VK_STRUCTURE_TYPE_PIPELINE_DEPTH_STENCIL_STATE_CREATE_INFO;

        info.depthTestEnable = VK_TRUE;
        info.depthWriteEnable = VK_TRUE;
        info.depthCompareOp = VK_COMPARE_OP_LESS;

        info.depthBoundsTestEnable = VK_FALSE;
        info.stencilTestEnable = VK_FALSE;

        info.minDepthBounds = 0.0f;
        info.maxDepthBounds = 1.0f;

        return info;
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