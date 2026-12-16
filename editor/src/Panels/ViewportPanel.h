#pragma once

#include "EditorPanel.h"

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

    protected:
        void OnDraw() override;
        void OnHidden() override;

    private:
        Core::GraphicsContext& m_GraphicsContext;

        bool m_MouseLookActive = false;
        bool m_CameraInputEnabled = false;
        bool m_StartMouseLook = false;
    };
}