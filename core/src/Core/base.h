#pragma once

#include <memory>

// A simple macro setup for DLL exports
#ifdef CORE_BUILD_DLL
    #define CORE_API __declspec(dllexport)
#else
    #define CORE_API __declspec(dllimport)
#endif

namespace Core
{
    template<typename T>
    using Unique = std::unique_ptr<T>;

    template<typename T, typename... Args>
    constexpr Unique<T> CreateUnique(Args&&... args)
    {
        return std::make_unique<T>(std::forward<Args>(args)...);
    }

    template<typename T>
    using Shared = std::shared_ptr<T>;
    template<typename T, typename... Args>
    constexpr Shared<T> CreateShared(Args&&... args)
    {
        return std::make_shared<T>(std::forward<Args>(args)...);
    }
}

#include "Debug/Assert.h"
#include "Debug/Logger.h"