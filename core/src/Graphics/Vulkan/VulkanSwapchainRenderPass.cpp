#include "pch.h"
#include "VulkanSwapchainRenderPass.h"

#include "Core/base.h"

namespace Core
{
    VulkanSwapchainRenderPass::~VulkanSwapchainRenderPass()
    {
        Shutdown();
    }

    void VulkanSwapchainRenderPass::Init(VkDevice device, VkFormat colorFormat)
    {
        ENGINE_CORE_ASSERT(
            device != VK_NULL_HANDLE,
            "Swapchain render pass requires a valid device!");

        ENGINE_CORE_ASSERT(
            colorFormat != VK_FORMAT_UNDEFINED,
            "Swapchain render pass requires a color format!");

        ENGINE_CORE_ASSERT(
            m_RenderPass == VK_NULL_HANDLE,
            "Shutdown the existing swapchain render pass first!");

        m_Device = device;

        VkAttachmentDescription colorAttachment{};
        colorAttachment.format = colorFormat;
        colorAttachment.samples = VK_SAMPLE_COUNT_1_BIT;
        colorAttachment.loadOp = VK_ATTACHMENT_LOAD_OP_CLEAR;
        colorAttachment.storeOp = VK_ATTACHMENT_STORE_OP_STORE;
        colorAttachment.stencilLoadOp = VK_ATTACHMENT_LOAD_OP_DONT_CARE;
        colorAttachment.stencilStoreOp = VK_ATTACHMENT_STORE_OP_DONT_CARE;
        colorAttachment.initialLayout = VK_IMAGE_LAYOUT_UNDEFINED;
        colorAttachment.finalLayout = VK_IMAGE_LAYOUT_PRESENT_SRC_KHR;

        VkAttachmentReference colorReference{};
        colorReference.attachment = 0;
        colorReference.layout = VK_IMAGE_LAYOUT_COLOR_ATTACHMENT_OPTIMAL;

        VkSubpassDescription subpass{};
        subpass.pipelineBindPoint = VK_PIPELINE_BIND_POINT_GRAPHICS;
        subpass.colorAttachmentCount = 1;
        subpass.pColorAttachments = &colorReference;

        VkSubpassDependency dependency{};
        dependency.srcSubpass = VK_SUBPASS_EXTERNAL;
        dependency.dstSubpass = 0;
        dependency.srcStageMask = VK_PIPELINE_STAGE_COLOR_ATTACHMENT_OUTPUT_BIT;
        dependency.dstStageMask = VK_PIPELINE_STAGE_COLOR_ATTACHMENT_OUTPUT_BIT;
        dependency.dstAccessMask = VK_ACCESS_COLOR_ATTACHMENT_WRITE_BIT;

        VkRenderPassCreateInfo createInfo{};
        createInfo.sType = VK_STRUCTURE_TYPE_RENDER_PASS_CREATE_INFO;
        createInfo.attachmentCount = 1;
        createInfo.pAttachments = &colorAttachment;
        createInfo.subpassCount = 1;
        createInfo.pSubpasses = &subpass;
        createInfo.dependencyCount = 1;
        createInfo.pDependencies = &dependency;
        
        const VkResult result = vkCreateRenderPass(
            m_Device,
            &createInfo,
            nullptr,
            &m_RenderPass
        );
        ENGINE_CORE_ASSERT(result == VK_SUCCESS,
            "Failed to create swapchain render pass!");
    }

    void VulkanSwapchainRenderPass::Shutdown()
    {
        if (m_RenderPass != VK_NULL_HANDLE)
        {
            vkDestroyRenderPass(m_Device, m_RenderPass, nullptr);
        }

        m_RenderPass = VK_NULL_HANDLE;
        m_Device = VK_NULL_HANDLE;
    }
}