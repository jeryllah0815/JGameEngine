#pragma once
#include "RendererAPI.h"

namespace Core 
{
    class Renderer 
    {
    public:
        static RendererAPI GetAPI() { return s_API; }
        
        // You can set this via a config file or command line arg later
        static void SetAPI(RendererAPI api) { s_API = api; }

    private:
        static RendererAPI s_API;
    };
}