#pragma once

#include <cstdint>
#include <string>
#include <vector>

#include "Core/base.h"

namespace Core
{
    struct ImageData
    {
        uint32_t Width = 0;
        uint32_t Height = 0;

        std::vector<uint8_t> Pixels;
    };

    namespace ImageLoader
    {
        CORE_API ImageData LoadRGBA8(const std::string& filepath);
    }
}
