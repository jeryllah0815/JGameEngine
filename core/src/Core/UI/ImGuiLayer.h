#pragma once

#include "Core/base.h"

struct ImGuiContext;
union SDL_Event;

namespace Core
{
    class Window;

    class CORE_API ImGuiLayer
    {
    public:
        explicit ImGuiLayer(Window& window);
        ~ImGuiLayer();

        void ProcessEvent(const SDL_Event& event);

        void NewFrame();
        void EndFrame();

        void RestartPlatformBackend(Window& window);

        bool HasVisibleWindows() const;
        
        ImGuiLayer(const ImGuiLayer&) = delete;
        ImGuiLayer& operator=(const ImGuiLayer&) = delete;
        ImGuiLayer(ImGuiLayer&&) = delete;
        ImGuiLayer& operator=(ImGuiLayer&&) = delete;
    private:
        void InitPlatformBackend(Window& window);
    private:
        ImGuiContext* m_Context = nullptr;
    };
}