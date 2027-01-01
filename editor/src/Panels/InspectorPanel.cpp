#include "InspectorPanel.h"

#include "Scene/Components/NameComponent.h"
#include "Scene/Components/TransformComponent.h"
#include "Scene/SceneEdit.h"
#include "SceneSelection.h"

namespace Editor
{
    InspectorPanel::InspectorPanel(Core::Scene& scene, SceneSelection& selection)
        : EditorPanel("Inspector")
        , m_Scene(scene)
        , m_Selection(selection)
    {
    }

    void InspectorPanel::OnDraw(Core::SceneEdit& edits)
    {
        (void)edits;

        if (!m_Selection.IsValid())
        {
            m_Selection.Clear();
            ImGui::TextDisabled("No selection");
            return;
        }

        const auto entity = m_Selection.Get();

        if (!m_Scene.Owns(entity))
        {
            m_Selection.Clear();
            ImGui::TextDisabled("No selection");
            return;
        }

        const auto* name = entity.GetComponent<Core::NameComponent>();
        ImGui::Text("%s", name ? name->Name.c_str() : "<unnamed>");

        if (entity.HasComponent<Core::TransformComponent>())
            ImGui::TextDisabled("Transform");

        if (ImGui::Button("Destroy Entity"))
            edits.DestroyEntity(entity);
    }


}
