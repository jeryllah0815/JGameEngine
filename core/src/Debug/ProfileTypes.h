#pragma once

#include <cstdint>
#include <limits>

namespace Core::Profiling
{
    using ScopeID = std::uint32_t;

    inline constexpr std::uint32_t NoParent = (std::numeric_limits<std::uint32_t>::max)();

    struct ProfileEvent
    {
        std::uint64_t StartNs = 0;
        std::uint64_t DurationNs = 0;

        ScopeID Scope = 0;
        std::uint32_t ParentIndex = NoParent;
    };

    struct ProfileFrame
    {
        std::uint64_t FrameNumber = 0;
        std::uint64_t DurationNs = 0;

        std::uint32_t EventCount = 0;
        std::uint32_t DroppedEventCount = 0;
    };
}
