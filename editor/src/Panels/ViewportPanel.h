#pragma once

#include "EditorPanel.h"
#include "Core/WindowHandle.h"

namespace Core
{
    class GraphicsContext;
}

namespace Editor
{
    class ViewportPanel final : public EditorPanel
    {
    public:
        explicit ViewportPanel(Core::GraphicsContext& graphics);

        void SetMouseLookActive(bool active) { m_MouseLookActive = active; }
        bool IsCameraInputEnabled() const { return m_CameraInputEnabled; }
        bool ShouldStartMouseLook() const { return m_StartMouseLook; }
        Core::WindowHandle GetInputWindow() const { return m_InputWindow; }

    protected:
        void OnDraw(Core::SceneEdit&) override;
        void OnHidden() override;

    private:
        void ResetInteractionState();

    private:
        Core::GraphicsContext& m_GraphicsContext;
        Core::WindowHandle m_InputWindow;

        bool m_MouseLookActive = false;
        bool m_CameraInputEnabled = false;
        bool m_StartMouseLook = false;
    };
}
