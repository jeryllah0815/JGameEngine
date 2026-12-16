#include "pch.h"
#include "ImGuiLayer.h"

#include "Core/Window.h"
#include "Graphics/Renderer.h"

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
            ImGuiConfigFlags_DockingEnable;

        ImGui::StyleColorsDark();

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

    ImGuiLayer::~ImGuiLayer()
    {
        ImGui_ImplSDL3_Shutdown();
        ImGui::DestroyContext(m_Context);
    }

    void ImGuiLayer::ProcessEvent(const SDL_Event& event)
    {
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
}