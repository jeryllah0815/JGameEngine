#pragma once
#include "Graphics/GraphicsContext.h"
#include <volk.h>

namespace Core
{
    class VulkanContext : public GraphicsContext
    {
    public:
        VulkanContext() = default;
        virtual ~VulkanContext() override;

        virtual void Init() override;
        virtual void SwapBuffers() override;
        virtual void Shutdown() override;
    private:
        void CreateInstance();
    private:
        VkInstance m_Instance = VK_NULL_HANDLE;
        VkDebugUtilsMessengerEXT m_DebugMessenger = VK_NULL_HANDLE;
    };
}