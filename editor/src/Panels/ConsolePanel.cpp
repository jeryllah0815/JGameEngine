#include "ConsolePanel.h"

#include "Debug/Logger.h"

namespace Editor
{
    void ConsolePanel::Draw()
    {
        ImGui::SetNextWindowSize(
            ImVec2{900.0f, 250.0f},
            ImGuiCond_FirstUseEver);

        if (ImGui::Begin("Console"))
        {
            m_Filter.Draw("Filter", 200.0f);

            ImGui::SameLine();
            ImGui::Checkbox("Auto-scroll", &m_AutoScroll);

            ImGui::SameLine();
            const bool copy = ImGui::Button("Copy");

            ImGui::Separator();

            const auto messages = Core::Logger::GetRecentMessages();

            if (ImGui::BeginChild(
                    "LogOutput",
                    ImVec2{0.0f, 0.0f},
                    ImGuiChildFlags_None,
                    ImGuiWindowFlags_HorizontalScrollbar))
            {
                const bool followBottom =
                    m_AutoScroll &&
                    ImGui::GetScrollY() >= ImGui::GetScrollMaxY() - 1.0f;

                if (copy)
                    ImGui::LogToClipboard();

                for (const auto& message : messages)
                {
                    if (m_Filter.PassFilter(message.c_str()))
                        ImGui::TextUnformatted(message.c_str());
                }

                if (copy)
                    ImGui::LogFinish();

                if (followBottom)
                    ImGui::SetScrollHereY(1.0f);
            }

            ImGui::EndChild();
        }

        ImGui::End();
    }
}