#pragma once
#include "Core/base.h"
#include "Core/Window.h"
namespace Core
{
    class Texture2D;
    struct ImageData;

    class GraphicsContext
    {
    public:
        virtual ~GraphicsContext() = default;

        virtual void Init(Window* window) = 0;
        virtual void SwapBuffers() = 0;
        virtual void Shutdown() = 0;

        virtual void RequestResize() = 0;
        virtual Unique<Texture2D> CreateTexture2D(const ImageData& imageData) = 0;

        static Unique<GraphicsContext> Create();
    };
}