#pragma once
#include "SDL3/SDL.h"

namespace Core 
{
    class Window
    {
    public:
        static Window* Create(const char* title, int width, int height);
    private:
        Window(const char* title, int width, int height);
        ~Window();
    private:
        SDL_Window* m_window;
    };
} // namespace Core