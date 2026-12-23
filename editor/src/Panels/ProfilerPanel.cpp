#include "ProfilerPanel.h"

#include <algorithm>
#include <cstddef>
#include <cmath>
#include <string_view>
#include <unordered_map>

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
            bool reset,
            std::optional<std::size_t>& selected,
            bool& scrubbing)
        {
            using Core::Profiling::ProfileHistory;

            constexpr double xMax = ProfileHistory::MaxFrames - 1;

            if (!ImPlot::BeginPlot(
                    "CPU Frame Time",
                    ImVec2{-1.0f, 280.0f}))
                return;

            double upperMs = 20.0;

            if (autoScaleY || reset)
            {
                for (std::size_t i = 0; i < count; ++i)
                    upperMs = std::max(upperMs, FrameTimeMs(i) * 1.1);
            }

            ImPlot::SetupLegend(
                ImPlotLocation_North,
                ImPlotLegendFlags_Outside |
                ImPlotLegendFlags_Horizontal);

            ImPlot::SetupAxes(
                "History slot",
                "Time (ms)",
                Core::Profiling::ProfileRecorder::IsPaused()
                    ? ImPlotAxisFlags_None
                    : ImPlotAxisFlags_LockMax,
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

                if (!ImGui::IsMouseDown(ImGuiMouseButton_Left))
                    scrubbing = false;

                if (ImPlot::IsPlotHovered() && !ImGui::GetIO().KeyShift)
                {
                    const auto index = std::llround(ImPlot::GetPlotMousePos().x - offset);

                    if (index >= 0 && index < static_cast<long long>(count))
                    {
                        const auto i = static_cast<std::size_t>(index);
                        const auto* frame = ProfileHistory::GetFrame(i);

                        ImGui::SetTooltip(
                            "Frame %llu\n%.3f ms",
                            static_cast<unsigned long long>(frame->FrameNumber),
                            FrameTimeMs(i));

                        if (ImGui::IsMouseClicked(ImGuiMouseButton_Left))
                        {
                            Core::Profiling::ProfileRecorder::SetPaused(true);
                            scrubbing = true;
                        }

                        if (scrubbing)
                            selected = i;
                    }

                }

                if (selected && *selected < count)
                {
                    const double x = offset + *selected;

                    ImPlot::PlotInfLines(
                        "##Selected",
                        &x,
                        1);
                }
            }

            ImPlot::EndPlot();
        }

        struct ScopeLabel
        {
            std::string_view Full;
            std::string_view Short;
        };

        std::string_view ShortenScopeName(std::string_view full)
        {
            auto name = full.substr(0, full.find('('));

            if (const auto space = name.rfind(' ');
                space != std::string_view::npos)
            {
                name.remove_prefix(space + 1);
            }

            if (name.starts_with("Core::"))
                return name.substr(6);

            if (name.starts_with("Editor::"))
                return name.substr(8);

            return full;
        }

        const ScopeLabel& GetScopeLabel(Core::Profiling::ScopeID id)
        {
            static std::unordered_map<Core::Profiling::ScopeID, ScopeLabel> labels;

            auto [it, inserted] = labels.try_emplace(id);
            if (inserted)
            {
                const auto full = Core::Profiling::ProfileRecorder::GetScopeName(id);
                it->second = {full, ShortenScopeName(full)};
            }

            return it->second;
        }

        void DrawChildren(
            const ProfileHierarchy& tree,
            std::size_t parent,
            std::uint64_t frameNs)
        {
            for (const auto index : tree.GetRow(parent).Children)
            {
                const auto& row = tree.GetRow(index);

                const auto& label = GetScopeLabel(row.Scope);

                const bool leaf = row.Children.empty();

                ImGuiTreeNodeFlags flags = ImGuiTreeNodeFlags_SpanFullWidth;

                if (leaf)
                {
                    flags |= ImGuiTreeNodeFlags_Leaf |
                            ImGuiTreeNodeFlags_NoTreePushOnOpen;
                }

                ImGui::TableNextRow();
                ImGui::TableSetColumnIndex(0);

                const bool open = ImGui::TreeNodeEx(
                    label.Full.data(),
                    flags,
                    "%.*s",
                    static_cast<int>(label.Short.size()),
                    label.Short.data());

                if (ImGui::IsItemHovered())
                    ImGui::SetTooltip("%s", label.Full.data());

                ImGui::TableSetColumnIndex(1);

                ImGui::Text(
                    "%.3f",
                    row.TotalNs / 1'000'000.0);

                ImGui::TableSetColumnIndex(2);

                ImGui::Text(
                    "%.3f",
                    row.SelfNs / 1'000'000.0);

                ImGui::TableSetColumnIndex(3);

                ImGui::Text("%u", row.Calls);

                ImGui::TableSetColumnIndex(4);

                ImGui::Text(
                    "%.1f%%",
                    frameNs
                        ? 100.0 * row.TotalNs / frameNs
                        : 0.0);

                if (open && !leaf)
                {
                    DrawChildren(tree, index, frameNs);

                    ImGui::TreePop();
                }
            }
        }

        void DrawHierarchy(
            ProfileHierarchy& tree,
            std::size_t frameIndex,
            const Core::Profiling::ProfileFrame& frame)
        {
            if (!ImGui::CollapsingHeader(
                    "CPU Hierarchy",
                    ImGuiTreeNodeFlags_DefaultOpen))
                return;

            if (frame.DroppedEventCount > 0)
            {
                ImGui::TextWrapped(
                    "Incomplete frame. Missing calls can inflate self time.");
            }

            constexpr auto flags =
                ImGuiTableFlags_RowBg |
                ImGuiTableFlags_BordersInnerV |
                ImGuiTableFlags_Resizable |
                ImGuiTableFlags_ScrollY;

            if (!ImGui::BeginTable(
                    "##CPUHierarchy",
                    5,
                    flags,
                    ImVec2{0.0f, 220.0f}))
                return;

            ImGui::TableSetupScrollFreeze(0, 1);

            ImGui::TableSetupColumn(
                "Scope",
                ImGuiTableColumnFlags_WidthStretch);

            ImGui::TableSetupColumn(
                "Total (ms)",
                ImGuiTableColumnFlags_WidthFixed,
                85.0f);

            ImGui::TableSetupColumn(
                "Self (ms)",
                ImGuiTableColumnFlags_WidthFixed,
                80.0f);

            ImGui::TableSetupColumn(
                "Calls",
                ImGuiTableColumnFlags_WidthFixed,
                50.0f);

            ImGui::TableSetupColumn(
                "Frame %",
                ImGuiTableColumnFlags_WidthFixed,
                70.0f);

            ImGui::TableHeadersRow();

            tree.Build(frameIndex, frame);

            DrawChildren(tree, 0, frame.DurationNs);

            ImGui::EndTable();
        }
    }
#endif

    ProfilerPanel::ProfilerPanel()
        : EditorPanel("Profiler", ImVec2{800.0f, 740.0f})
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
        const bool live = !ProfileRecorder::IsPaused();
        if (live || count == 0)
        {
            m_SelectedIndex.reset();
            m_Scrubbing = false;
        }

        auto& input = ImPlot::GetInputMap();
        const int previousPanMod = input.PanMod;
        input.PanMod = ImGuiMod_Shift;

        DrawFrameGraph(count, m_AutoScaleY, reset || (paused && live), m_SelectedIndex, m_Scrubbing);

        input.PanMod = previousPanMod;

        ImGui::Text("Stored frames: %zu", count);

        if (count == 0)
            return;

        const auto frameIndex = m_SelectedIndex.value_or(count - 1);
        const auto* frame = ProfileHistory::GetFrame(frameIndex);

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

        DrawHierarchy(m_Hierarchy, frameIndex, *frame);
#else
        ImGui::TextWrapped("Enable JGE_ENABLE_INTERNAL_PROFILER in CMake and rebuild.");
#endif
    }
}
