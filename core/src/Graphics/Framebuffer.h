#pragma once
#include <cstdint>

namespace Core
{
    class Framebuffer
    {
    public:
        virtual ~Framebuffer() = default;

        virtual uint32_t GetWidth() const = 0;
        virtual uint32_t GetHeight() const = 0;
    };
}
