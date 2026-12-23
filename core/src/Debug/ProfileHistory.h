#pragma once

#include <cstddef>
#include <span>

#include "Core/Export.h"
#include "Debug/ProfileTypes.h"

namespace Core::Profiling
{
    class CORE_API ProfileHistory
    {
    public:
        static constexpr std::size_t MaxFrames = 300;

        static std::size_t GetFrameCount();
        static const ProfileFrame* GetFrame(std::size_t index);
        static const ProfileEvent* GetEvent(std::size_t frameIndex, std::size_t eventIndex);

        static void Clear();

        ProfileHistory() = delete;
    private:
        friend class ProfileRecorder;

        static void Push(const ProfileFrame& frame, std::span<const ProfileEvent> events);
    };
}
