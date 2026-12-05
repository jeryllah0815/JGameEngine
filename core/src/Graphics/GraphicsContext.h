#pragma once
#include "Core/base.h"
#include "Core/Window.h"
namespace Core
{
    class GraphicsContext
    {
    public:
        virtual ~GraphicsContext() = default;

        virtual void Init(Window* window) = 0;
        virtual void SwapBuffers() = 0;
        virtual void Shutdown() = 0;

        virtual void RequestResize() = 0;

        static Unique<GraphicsContext> Create();
    };
}