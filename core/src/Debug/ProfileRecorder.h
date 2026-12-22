#pragma once

#include <string_view>

#include "Core/Export.h"
#include "Debug/ProfileTypes.h"

namespace Core::Profiling
{
    class CORE_API ProfileRecorder
    {
    public:
        static ScopeID RegisterScope(std::string_view name);
        static std::string_view GetScopeName(ScopeID id);

        ProfileRecorder() = delete;
    };
}
