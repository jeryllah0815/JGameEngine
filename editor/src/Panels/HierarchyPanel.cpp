#include "HierarchyPanel.h"

namespace Editor
{
    HierarchyPanel::HierarchyPanel()
        : EditorPanel("Hierarchy")
    {
    }

    void HierarchyPanel::OnDraw()
    {
        ImGui::TextUnformatted("Demo Scene");
    }
}
