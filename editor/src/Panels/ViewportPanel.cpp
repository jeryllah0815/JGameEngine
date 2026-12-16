#include "ViewportPanel.h"

#include <algorithm>
#include <cstdint>

#include "Core/UI/UIRenderer.h"
#include "Graphics/GraphicsContext.h"


namespace Editor
{
    ViewportPanel::ViewportPanel(Core::GraphicsContext& graphics)
        : EditorPanel("Viewport", ImVec2{800.0f, 500.0f}),
          m_GraphicsContext(graphics)
    {
    }

    void ViewportPanel::OnDraw()
    {
        m_InputWindow = {};
        m_CameraInputEnabled = false;
        m_StartMouseLook = false;

        const ImVec2 available = ImGui::GetContentRegionAvail();

        if (available.x <= 0.0f || available.y <= 0.0f)
            return;

        const ImGuiViewport* viewport = ImGui::GetWindowViewport();

        const uint32_t windowID = static_cast<uint32_t>(
            reinterpret_cast<std::uintptr_t>(
                viewport->PlatformHandle));

        m_InputWindow = Core::WindowHandle(windowID);

        const ImVec2 framebufferScale =
            ImGui::GetWindowViewport()->FramebufferScale;

        const uint32_t pixelWidth = std::max(
            1u,
            static_cast<uint32_t>(available.x * framebufferScale.x));

        const uint32_t pixelHeight = std::max(
            1u,
            static_cast<uint32_t>(available.y * framebufferScale.y));

        m_GraphicsContext.RequestSceneResize(pixelWidth, pixelHeight);

        const auto& texture = m_GraphicsContext.GetSceneColorTexture();

        const float width = static_cast<float>(texture.GetWidth());
        const float height = static_cast<float>(texture.GetHeight());

        const float scale = std::min(
            available.x / width,
            available.y / height);

        const ImTextureID textureID = m_GraphicsContext.GetUIRenderer().RegisterTexture(texture);

        ImGui::Image(
            textureID,
            ImVec2{width * scale, height * scale});

        const bool imageHovered = ImGui::IsItemHovered();

        const bool inputBlocked =
            ImGui::GetIO().WantTextInput ||
            ImGui::IsPopupOpen(
                nullptr,
                ImGuiPopupFlags_AnyPopup);

        m_CameraInputEnabled =
            m_InputWindow.IsValid() &&
            !inputBlocked &&
            (imageHovered || m_MouseLookActive);

        m_StartMouseLook =
            m_CameraInputEnabled &&
            imageHovered &&
            ImGui::IsMouseClicked(ImGuiMouseButton_Right);

        if (m_StartMouseLook)
            ImGui::SetWindowFocus();
    }

    void ViewportPanel::OnHidden()
    {
        m_InputWindow = {};
        m_CameraInputEnabled = false;
        m_StartMouseLook = false;
    }
}