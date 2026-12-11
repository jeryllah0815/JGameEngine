#include "pch.h"
#include "ImageLoader.h"
#include "Core/base.h"

#include <cstddef>
#include <format>
#include <memory>
#define STB_IMAGE_IMPLEMENTATION
#include <stb_image.h>

namespace Core::ImageLoader
{
    ImageData LoadRGBA8(const std::string& filepath)
    {
        int width = 0;
        int height = 0;

        using DecodedPixels = std::unique_ptr<stbi_uc, decltype(&stbi_image_free)>;

        DecodedPixels decoded(
            stbi_load(
                filepath.c_str(),
                &width,
                &height,
                nullptr,
                STBI_rgb_alpha),
            &stbi_image_free);

        ENGINE_CORE_ASSERT(decoded != nullptr, std::format("Failed to load image '{}'", filepath));
        ENGINE_CORE_ASSERT(width > 0 && height > 0, "Decoded image dimensions must be positive!");

        const std::size_t byteCount = static_cast<std::size_t>(width) * static_cast<std::size_t>(height) * 4;

        ImageData result{};
        result.Width = static_cast<uint32_t>(width);
        result.Height = static_cast<uint32_t>(height);

        result.Pixels.assign(decoded.get(), decoded.get() + byteCount);

        return result;
    }
}
