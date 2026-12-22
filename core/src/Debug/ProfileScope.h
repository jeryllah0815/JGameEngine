#pragma once

#include <cstdint>

#include "Debug/ProfileRecorder.h"

namespace Core::Profiling
{
    class ProfileScope
    {
    public:
        explicit ProfileScope(ScopeID id)
            : m_EventIndex(ProfileRecorder::BeginScope(id))
        {
        }

        ~ProfileScope()
        {
            ProfileRecorder::EndScope(m_EventIndex);
        }

        ProfileScope(const ProfileScope&) = delete;
        ProfileScope& operator=(const ProfileScope&) = delete;
        ProfileScope(ProfileScope&&) = delete;
        ProfileScope& operator=(ProfileScope&&) = delete;

    private:
        std::uint32_t m_EventIndex;
    };
}
