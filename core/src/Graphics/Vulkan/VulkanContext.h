#pragma once
#include <volk.h>
#include "Graphics/GraphicsContext.h"
#include "VulkanValidator.h"
#include "VulkanDevice.h"

namespace Core
{
    class VulkanContext : public GraphicsContext
    {
    public:
        VulkanContext() = default;
        virtual ~VulkanContext() override;

        virtual void Init(Window* window) override;
        virtual void SwapBuffers() override;
        virtual void Shutdown() override;
    private:
        void CreateInstance();
    private:
        VkInstance m_Instance = VK_NULL_HANDLE;
        VulkanValidator m_Validator;  
        VulkanDevice m_VKDevice;  
        VkSurfaceKHR m_Surface;

        Window* m_Window;
    };
}