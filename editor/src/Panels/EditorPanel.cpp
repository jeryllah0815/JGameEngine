#include "EditorPanel.h"

#include <utility>

namespace Editor
{
    EditorPanel::EditorPanel(
        std::string title,
        ImVec2 initialSize)
        : m_Title(std::move(title))
        , m_InitialSize(initialSize)
    {
    }

    void EditorPanel::Draw()
    {
        if (!m_IsOpen)
        {
            OnHidden();
            return;
        }

        ImGui::SetNextWindowSize(m_InitialSize, ImGuiCond_FirstUseEver);
        
        const bool visible = ImGui::Begin(
            m_Title.c_str(),
            &m_IsOpen);
        
        if (visible && m_IsOpen)
            OnDraw();
        else
            OnHidden();

        ImGui::End();
    }
}