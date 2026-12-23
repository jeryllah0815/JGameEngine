#pragma once

#include <cstddef>
#include <cstdint>
#include <vector>

#include "Debug/ProfileHistory.h"

namespace Editor
{
    class ProfileHierarchy
    {
    public:
        struct Row
        {
            Core::Profiling::ScopeID Scope = 0;

            std::uint64_t TotalNs = 0;
            std::uint64_t SelfNs = 0;

            std::uint32_t Calls = 0;

            std::vector<std::size_t> Children;
        };

        void Build(std::size_t frameIndex, const Core::Profiling::ProfileFrame& frame);
        const Row& GetRow(std::size_t index) const { return m_Rows[index]; }
    private:
        std::uint64_t m_FrameNumber = 0;

        std::vector<Row> m_Rows;
        std::vector<std::size_t> m_EventRows;
    };
}
