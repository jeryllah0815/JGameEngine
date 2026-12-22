#pragma once

#if defined(TRACY_ENABLE)

#include <tracy/Tracy.hpp>

#define ENGINE_PROFILE_FUNCTION() ZoneScoped
#define ENGINE_PROFILE_SCOPE(name) ZoneScopedN(name)
#define ENGINE_PROFILE_FRAME() FrameMark

#else

#define ENGINE_PROFILE_FUNCTION() ((void)0)
#define ENGINE_PROFILE_SCOPE(name) ((void)0)
#define ENGINE_PROFILE_FRAME() ((void)0)

#endif
