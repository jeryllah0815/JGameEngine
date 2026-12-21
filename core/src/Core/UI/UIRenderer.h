#pragma once

#include "Core/base.h"
#include <imgui.h>

namespace Core
{
    class Texture2D;

    class CORE_API UIRenderer
    {
    public:
        virtual ~UIRenderer() = default;

        virtual void NewFrame() = 0;
        virtual ImTextureID RegisterTexture(const Texture2D& texture) = 0;
        virtual void UnregisterTexture(const Texture2D& texture) = 0;
    };
}
