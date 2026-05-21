#pragma once
#include "core/base.h"

namespace Core
{

    struct FramebufferSpecification
    {
        uint32_t Width = 0;
        uint32_t Height = 0;
        
        bool IsSwapChainTarget = false;
    };


    class Framebuffer
    {
    public:
        virtual ~Framebuffer() = default;

        virtual void Bind() = 0;
        virtual void Unbind() = 0;
        virtual void Resize(uint32_t width, uint32_t height) = 0;
        virtual void* GetNativeHandle() const = 0;

        const FramebufferSpecification& GetSpecification() const { return m_Specification; }

        static std::shared_ptr<Framebuffer> Create(const FramebufferSpecification& spec);

    protected:
        FramebufferSpecification m_Specification;
    };
}