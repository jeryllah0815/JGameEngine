#include "HierarchyPanel.h"

#include "Scene/Components/NameComponent.h"
#include "SceneSelection.h"

namespace Editor
{
     HierarchyPanel::HierarchyPanel(Core::Scene& scene, SceneSelection& selection)
        : EditorPanel("Hierarchy")
        , m_Scene(scene)
        , m_Selection(selection)
    {
    }

    void HierarchyPanel::OnDraw(Core::SceneEdit&)
    {
        ImGui::TextUnformatted("Demo Scene");

        m_Scene.ForEach<const Core::NameComponent>(
            [&](Core::SceneEntity entity, const Core::NameComponent& name)
            {
                const bool selected = m_Selection.Matches(m_Scene, entity);

                if (ImGui::Selectable(name.Name.c_str(), selected))
                    m_Selection.Set(m_Scene, entity);
            });
    }
}
