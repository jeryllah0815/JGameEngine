#pragma once

#include "EditorPanel.h"

namespace Core
{
    class Scene;
}

namespace Editor
{
    class SceneSelection;

    class HierarchyPanel final : public EditorPanel
    {
    public:
        HierarchyPanel(Core::Scene& scene, SceneSelection& selection);

        HierarchyPanel(const HierarchyPanel&) = delete;
        HierarchyPanel& operator=(const HierarchyPanel&) = delete;
        HierarchyPanel(HierarchyPanel&&) = delete;
        HierarchyPanel& operator=(HierarchyPanel&&) = delete;
    protected:
        void OnDraw(Core::SceneEdit&) override;

private:
        Core::Scene& m_Scene;
        SceneSelection& m_Selection;
    };
}
