#pragma once

#include <imgui.h>

#include <string>

namespace Core
{
    class SceneEdit;
}

namespace Editor
{
    class EditorPanel
    {
    public:
        explicit EditorPanel(std::string title, ImVec2 initialSize = ImVec2{400.0f, 300.0f});
        virtual ~EditorPanel() = default;

        void Draw(Core::SceneEdit& edits);
        void SetOpen(bool open) { m_IsOpen = open; }

        const std::string& GetName() const { return m_Title; }
        bool IsOpen() const { return m_IsOpen; }

        EditorPanel(const EditorPanel&) = delete;
        EditorPanel& operator=(const EditorPanel&) = delete;
        EditorPanel(EditorPanel&&) = delete;
        EditorPanel& operator=(EditorPanel&&) = delete;

    protected:
        virtual void OnDraw(Core::SceneEdit& edits) = 0;
        virtual void OnHidden() {}

    private:
        std::string m_Title;
        ImVec2 m_InitialSize;
        bool m_IsOpen = true;
    };
}
