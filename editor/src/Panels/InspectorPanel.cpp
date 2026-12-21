#include "InspectorPanel.h"

namespace Editor
{
    InspectorPanel::InspectorPanel()
        : EditorPanel("Inspector")
    {
    }

    void InspectorPanel::OnDraw()
    {
        ImGui::TextDisabled("No selection");
    }
}
