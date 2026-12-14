#pragma once

#include <cstdint>

namespace Core
{
    enum class TextureColorSpace
    {
        SRGB,
        Linear
    };
    
    class Texture2D
    {
    public:
        virtual ~Texture2D() = default;

        virtual uint32_t GetWidth() const = 0;
        virtual uint32_t GetHeight() const = 0;
    };
}