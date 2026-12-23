#include "ProfilerPanel.h"

#include "Debug/ProfileHistory.h"
#include "Debug/ProfileRecorder.h"

namespace Editor
{
    ProfilerPanel::ProfilerPanel()
        : EditorPanel("Profiler", ImVec2{600.0f, 300.0f})
    {
    }

    void ProfilerPanel::OnDraw()
    {
#if defined(JGE_ENABLE_INTERNAL_PROFILER)

        using namespace Core::Profiling;

        const bool paused = ProfileRecorder::IsPaused();

        if (ImGui::Button(paused ? "Resume" : "Pause"))
            ProfileRecorder::SetPaused(!paused);

        ImGui::SameLine();

        if (ImGui::Button("Clear"))
            ProfileHistory::Clear();

        ImGui::SameLine();

        ImGui::TextUnformatted(ProfileRecorder::IsPaused() ? "Paused" : "Recording");

        ImGui::Separator();

        const auto count = ProfileHistory::GetFrameCount();

        ImGui::Text("Stored frames: %zu", count);

        if (count == 0)
            return;

        const auto* frame = ProfileHistory::GetFrame(count - 1);

        ImGui::Text(
            "Frame: %llu",
            static_cast<unsigned long long>(frame->FrameNumber));

        ImGui::Text(
            "CPU time: %.3f ms",
            frame->DurationNs / 1'000'000.0);

        ImGui::Text(
            "Events: %u",
            frame->EventCount);

        ImGui::Text(
            "Dropped: %u",
            frame->DroppedEventCount);
#else
        ImGui::TextWrapped("Enable JGE_ENABLE_INTERNAL_PROFILER in CMake and rebuild.");
#endif
    }
}
