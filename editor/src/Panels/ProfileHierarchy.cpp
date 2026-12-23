#include "ProfileHierarchy.h"

namespace Editor
{
    void ProfileHierarchy::Build(std::size_t frameIndex, const Core::Profiling::ProfileFrame& frame)
    {
        using namespace Core::Profiling;

        if (m_FrameNumber == frame.FrameNumber && !m_Rows.empty())
            return;

        m_FrameNumber = frame.FrameNumber;
        m_EventRows.resize(frame.EventCount);

        const std::size_t capacity = static_cast<std::size_t>(frame.EventCount) + 1;

        if (m_Rows.size() < capacity)
            m_Rows.resize(capacity);

        m_Rows[0].Children.clear();

        std::size_t nextRow = 1;

        for (std::size_t i = 0; i < frame.EventCount; ++i)
        {
            const auto& event = *ProfileHistory::GetEvent(frameIndex, i);

            const auto parent =
                event.ParentIndex == NoParent
                    ? 0
                    : m_EventRows[event.ParentIndex];

            auto& siblings = m_Rows[parent].Children;

            std::size_t index = 0;

            // TODO: Change O(n^2) soln to something faster in the future
            for (const auto child : siblings)
            {
                if (m_Rows[child].Scope == event.Scope)
                {
                    index = child;
                    break;
                }
            }

            if (index == 0)
            {
                index = nextRow++;

                siblings.push_back(index);

                auto& row = m_Rows[index];

                row.Scope = event.Scope;
                row.TotalNs = 0;
                row.SelfNs = 0;
                row.Calls = 0;
                row.Children.clear();
            }

            m_EventRows[i] = index;

            auto& row = m_Rows[index];

            row.TotalNs += event.DurationNs;
            row.SelfNs += event.DurationNs;

            ++row.Calls;

            if (parent != 0)
                m_Rows[parent].SelfNs -= event.DurationNs;
        }
    }
}
