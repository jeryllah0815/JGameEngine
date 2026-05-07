#pragma once
#include "base.h"
#include "Events/EventDispatcher.h"

class SDL_Window;

namespace Core 
{
    struct WindowProps
    {
        const char* title;
        int width;
        int height;

        WindowProps(const char* title = "Core Engine", int width = 800, int height = 600)
            : title(title), width(width), height(height) {}
    };

    class CORE_API Window
    {
    public:
        Window(const WindowProps& props = WindowProps(), EventDispatcher* eventDispatcher = nullptr);
        ~Window();
    private:
        SDL_Window* m_window = nullptr;
        EventDispatcher* m_eventDispatcher = nullptr;
    };
} // namespace Core