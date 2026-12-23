#include "ProfilerPanel.h"

#include <algorithm>
#include <cstddef>

#include <implot.h>

#include "Debug/ProfileHistory.h"
#include "Debug/ProfileRecorder.h"

namespace Editor
{
#if defined(JGE_ENABLE_INTERNAL_PROFILER)
    namespace
    {
        double FrameTimeMs(std::size_t index)
        {
            const auto* frame = Core::Profiling::ProfileHistory::GetFrame(index);
            return frame->DurationNs / 1'000'000.0;
        }

        void DrawFrameGraph(
            std::size_t count,
            bool autoScaleY,
            bool reset)
        {
            using Core::Profiling::ProfileHistory;

            constexpr double xMax = ProfileHistory::MaxFrames - 1;

            if (!ImPlot::BeginPlot(
                    "CPU Frame Time",
                    ImVec2{-1.0f, 180.0f}))
                return;

            double upperMs = 20.0;

            if (autoScaleY || reset)
            {
                for (std::size_t i = 0; i < count; ++i)
                    upperMs = std::max(upperMs, FrameTimeMs(i) * 1.1);
            }

            ImPlot::SetupAxes(
                "History slot",
                "Time (ms)",
                ImPlotAxisFlags_LockMax,
                ImPlotAxisFlags_LockMin);

            ImPlot::SetupAxisLimits(
                ImAxis_X1,
                0.0,
                xMax,
                reset ? ImPlotCond_Always : ImPlotCond_Once);

            ImPlot::SetupAxisLimitsConstraints(
                ImAxis_X1,
                0.0,
                xMax);

            ImPlot::SetupAxisZoomConstraints(
                ImAxis_X1,
                1.0,
                xMax);

            ImPlot::SetupAxisLimits(
                ImAxis_Y1,
                0.0,
                upperMs,
                autoScaleY || reset
                    ? ImPlotCond_Always
                    : ImPlotCond_Once);

            constexpr double budget60 = 1000.0 / 60.0;
            constexpr double budget120 = 1000.0 / 120.0;

            ImPlotSpec horizontal;
            horizontal.Flags = ImPlotInfLinesFlags_Horizontal;

            ImPlot::PlotInfLines(
                "60 FPS budget",
                &budget60,
                1,
                horizontal);

            ImPlot::PlotInfLines(
                "120 FPS budget",
                &budget120,
                1,
                horizontal);

            if (count > 0)
            {
                double offset = static_cast<double>(
                    ProfileHistory::MaxFrames - count);

                const auto getPoint = [](int index, void* data)
                    -> ImPlotPoint
                {
                    const double first =
                        *static_cast<const double*>(data);

                    return {
                        first + index,
                        FrameTimeMs(static_cast<std::size_t>(index))
                    };
                };

                ImPlotSpec line;

                if (count == 1)
                    line.Marker = ImPlotMarker_Circle;

                ImPlot::PlotLineG(
                    "CPU",
                    getPoint,
                    &offset,
                    static_cast<int>(count),
                    line);
            }

            ImPlot::EndPlot();
        }
    }
#endif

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

        ImGui::SameLine();

        const bool reset = ImGui::Button("Reset view");

        ImGui::SameLine();

        ImGui::Checkbox("Auto Y", &m_AutoScaleY);

        ImGui::Separator();

        const auto count = ProfileHistory::GetFrameCount();

        DrawFrameGraph(count, m_AutoScaleY, reset);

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
