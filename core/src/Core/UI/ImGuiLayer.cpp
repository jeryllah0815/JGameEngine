#include "pch.h"
#include "ImGuiLayer.h"

#include "Core/Window.h"
#include "Graphics/Renderer.h"

#include <cstdint>
#include <SDL3/SDL.h>
#include <imgui.h>
#include <imgui_impl_sdl3.h>

namespace Core
{
    ImGuiLayer::ImGuiLayer(Window& window)
    {
        IMGUI_CHECKVERSION();

        m_Context = ImGui::CreateContext();

        ENGINE_CORE_ASSERT(m_Context != nullptr, "Failed to create ImGui context!");

        ImGuiIO& io = ImGui::GetIO();

        io.ConfigFlags |=
            ImGuiConfigFlags_NavEnableKeyboard |
            ImGuiConfigFlags_DockingEnable |
            ImGuiConfigFlags_ViewportsEnable;

        io.ConfigDockingTransparentPayload = true;
        io.ConfigViewportsNoDefaultParent = false;

        ImGui::StyleColorsDark();

        ImGuiStyle& style = ImGui::GetStyle();

        style.WindowRounding = 0.0f;
        style.Colors[ImGuiCol_WindowBg].w = 1.0f;

        InitPlatformBackend(window);
    }

    ImGuiLayer::~ImGuiLayer()
    {
        ImGui_ImplSDL3_Shutdown();
        ImGui::DestroyContext(m_Context);
    }

    void ImGuiLayer::ProcessEvent(const SDL_Event& event)
    {
        if (event.type == SDL_EVENT_WINDOW_MOVED && ImGui::IsMouseDragging(ImGuiMouseButton_Left))
        {
            const auto windowID = static_cast<std::uintptr_t>(event.window.windowID);
            const ImGuiViewport* viewport = ImGui::FindViewportByPlatformHandle(reinterpret_cast<void*>(windowID));

            if (viewport && viewport != ImGui::GetMainViewport() &&
                static_cast<int>(viewport->Pos.x) == event.window.data1 &&
                static_cast<int>(viewport->Pos.y) == event.window.data2)
            {
                return;
            }
        }
        ImGui_ImplSDL3_ProcessEvent(&event);
    }

    void ImGuiLayer::NewFrame()
    {
        ImGui_ImplSDL3_NewFrame();
        ImGui::NewFrame();
    }

    void ImGuiLayer::EndFrame()
    {
        ImGui::Render();
    }

    void ImGuiLayer::RestartPlatformBackend(Window& window)
    {
        ENGINE_CORE_ASSERT(ImGui::GetIO().BackendRendererUserData == nullptr,
                           "Shut down the ImGui renderer before restarting its platform backend!");

        ImGui_ImplSDL3_Shutdown();

        InitPlatformBackend(window);
    }

    bool ImGuiLayer::HasVisibleWindows() const
    {
        for (const ImGuiViewport* viewport : ImGui::GetPlatformIO().Viewports)
        {
            const auto id = GetWindowHandle(*viewport).GetID();

            SDL_Window* window = id != 0 ? SDL_GetWindowFromID(id) : nullptr;

            if (!window)
                continue;

            const SDL_WindowFlags flags = SDL_GetWindowFlags(window);

            if (flags & (SDL_WINDOW_HIDDEN | SDL_WINDOW_MINIMIZED))
                continue;

            int width = 0;
            int height = 0;

            if (SDL_GetWindowSizeInPixels(window, &width, &height) && width > 0 && height > 0)
            {
                return true;
            }
        }

        return false;
    }

    WindowHandle ImGuiLayer::GetWindowHandle(const ImGuiViewport& viewport)
    {
        const auto windowID = static_cast<uint32_t>(reinterpret_cast<std::uintptr_t>(viewport.PlatformHandle));

        return WindowHandle(windowID);
    }

    void ImGuiLayer::InitPlatformBackend(Window& window)
    {
        bool initialized = false;
        switch (Renderer::GetAPI())
        {
        case RendererAPI::Vulkan:
            initialized = ImGui_ImplSDL3_InitForVulkan(window.GetSDLWindow());
            break;
        default:
            ENGINE_CORE_ASSERT(false, "Unsupported graphics API for ImGui SDL3 initialization!");
            break;
        }

        ENGINE_CORE_ASSERT(initialized, "Failed to initialize ImGui SDL3 backend!");
    }
}
