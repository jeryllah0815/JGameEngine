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

        static bool IsPaused();
        static void SetPaused(bool paused);


        static void BeginFrame();
        static void EndFrame();
        static void CancelFrame();

        static std::uint32_t BeginScope(ScopeID id);
        static void EndScope(std::uint32_t index);

        ProfileRecorder() = delete;
    };
}
