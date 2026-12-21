#pragma once
#include "RendererAPI.h"

namespace Core
{
    class Renderer
    {
    public:
        static void SetAPI(RendererAPI api) { s_API = api; }
        static RendererAPI GetAPI() { return s_API; }

    private:
        static RendererAPI s_API;
    };
}
