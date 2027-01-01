#pragma once

#include "EditorPanel.h"

namespace Core
{
    class Scene;
}

namespace Editor
{
    class SceneSelection;

    class InspectorPanel final : public EditorPanel
    {
    public:
        InspectorPanel(Core::Scene& scene, SceneSelection& selection);

        InspectorPanel(const InspectorPanel&) = delete;
        InspectorPanel& operator=(const InspectorPanel&) = delete;
        InspectorPanel(InspectorPanel&&) = delete;
        InspectorPanel& operator=(InspectorPanel&&) = delete;
    protected:
        void OnDraw(Core::SceneEdit& edits) override;

    private:
        Core::Scene& m_Scene;
        SceneSelection& m_Selection;
    };
}
