#pragma once

// ============================================================
// Internal Profiler
// ============================================================

#if defined(JGE_ENABLE_INTERNAL_PROFILER)

#include <source_location>

#include "Debug/ProfileScope.h"

#define JGE_JOIN_IMPL(a, b) a##b
#define JGE_JOIN(a, b) JGE_JOIN_IMPL(a, b)

#define JGE_INTERNAL_SCOPE(name)                                    \
    static const auto JGE_JOIN(jgeScopeID_, __LINE__) =             \
        ::Core::Profiling::ProfileRecorder::RegisterScope(name);    \
    ::Core::Profiling::ProfileScope JGE_JOIN(jgeScope_, __LINE__){  \
        JGE_JOIN(jgeScopeID_, __LINE__) }

#define JGE_INTERNAL_FUNCTION() \
    JGE_INTERNAL_SCOPE(std::source_location::current().function_name())

#define JGE_INTERNAL_BEGIN_FRAME() \
    ::Core::Profiling::ProfileRecorder::BeginFrame()

#define JGE_INTERNAL_END_FRAME() \
    ::Core::Profiling::ProfileRecorder::EndFrame()

#define JGE_INTERNAL_CANCEL_FRAME() \
    ::Core::Profiling::ProfileRecorder::CancelFrame()

#else

#define JGE_INTERNAL_SCOPE(name) ((void)0)
#define JGE_INTERNAL_FUNCTION() ((void)0)
#define JGE_INTERNAL_BEGIN_FRAME() ((void)0)
#define JGE_INTERNAL_END_FRAME() ((void)0)
#define JGE_INTERNAL_CANCEL_FRAME() ((void)0)

#endif

// ============================================================
// Tracy Profiler
// ============================================================

#if defined(TRACY_ENABLE)

#include <tracy/Tracy.hpp>

#define JGE_TRACY_FUNCTION() ZoneScoped
#define JGE_TRACY_SCOPE(name) ZoneScopedN(name)
#define JGE_TRACY_END_FRAME() FrameMark

#else

#define JGE_TRACY_FUNCTION() ((void)0)
#define JGE_TRACY_SCOPE(name) ((void)0)
#define JGE_TRACY_END_FRAME() ((void)0)

#endif

// ============================================================
// Public Profiling Interface
// ============================================================

#define ENGINE_PROFILE_FUNCTION() \
    JGE_INTERNAL_FUNCTION();      \
    JGE_TRACY_FUNCTION()

#define ENGINE_PROFILE_SCOPE(name) \
    JGE_INTERNAL_SCOPE(name);      \
    JGE_TRACY_SCOPE(name)

#define ENGINE_PROFILE_BEGIN_FRAME() \
    JGE_INTERNAL_BEGIN_FRAME()

#define ENGINE_PROFILE_END_FRAME() \
    do                             \
    {                              \
        JGE_INTERNAL_END_FRAME();  \
        JGE_TRACY_END_FRAME();     \
    } while (false)

#define ENGINE_PROFILE_CANCEL_FRAME() \
    JGE_INTERNAL_CANCEL_FRAME()
