#pragma once

#include "Debug/Logger.h"
#include <filesystem>
#include <type_traits>
#include <cstdlib>

#define ENGINE_ENABLE_ASSERTS

#ifdef ENGINE_ENABLE_ASSERTS
// Helper macros for MSVC preprocessor expansion compatibility
#define ENGINE_EXPAND_MACRO(x) x
#define ENGINE_STRINGIFY_MACRO(x) #x

#if defined(_MSC_VER)
#include <intrin.h>
#define ENGINE_DEBUG_BREAK() __debugbreak()
#elif defined(__clang__) || defined(__GNUC__)
#define ENGINE_DEBUG_BREAK() __builtin_trap()
#else
#include <cstdlib>
#define ENGINE_DEBUG_BREAK() std::abort()
#endif
#define ENGINE_INTERNAL_ASSERT_IMPL(prefix, check, msg, ...)                                                           \
    do                                                                                                                 \
    {                                                                                                                  \
        using CleanType = std::decay_t<decltype(check)>;                                                               \
                                                                                                                       \
        static_assert(!std::is_pointer_v<CleanType> && !std::is_array_v<CleanType>,                                    \
                      "ENGINE_ASSERT: use a boolean expression!");                                                     \
                                                                                                                       \
        if (!(check))                                                                                                  \
        {                                                                                                              \
            prefix##ERROR(msg, __VA_ARGS__);                                                                           \
            ENGINE_DEBUG_BREAK();                                                                                      \
            std::abort();                                                                                              \
        }                                                                                                              \
    } while (false)
// Variant A: Handled when a custom error message is provided
#define ENGINE_INTERNAL_ASSERT_WITH_MSG(prefix, check, ...)                                                            \
    ENGINE_INTERNAL_ASSERT_IMPL(prefix, check, "Assertion failed: {0}", __VA_ARGS__)

// Variant B: Handled when only the condition is checked (automatically stringifies the expression, file, and line)
#define ENGINE_INTERNAL_ASSERT_NO_MSG(prefix, check)                                                                   \
    ENGINE_INTERNAL_ASSERT_IMPL(prefix,                                                                                \
                                check,                                                                                 \
                                "Assertion '{0}' failed at {1}:{2}",                                                   \
                                ENGINE_STRINGIFY_MACRO(check),                                                         \
                                std::filesystem::path(__FILE__).filename().string(),                                   \
                                __LINE__)

// Overloading infrastructure to shift arguments and pick the right macro variant
#define ENGINE_INTERNAL_ASSERT_GET_MACRO_NAME(arg1, arg2, macro, ...) macro
#define ENGINE_INTERNAL_ASSERT_GET_MACRO(...)                                                                          \
    ENGINE_EXPAND_MACRO(ENGINE_INTERNAL_ASSERT_GET_MACRO_NAME(                                                         \
        __VA_ARGS__, ENGINE_INTERNAL_ASSERT_WITH_MSG, ENGINE_INTERNAL_ASSERT_NO_MSG))

// Game/Client-side assertion macro: Routes to LOG_ERROR
#define ENGINE_ASSERT(...) ENGINE_EXPAND_MACRO(ENGINE_INTERNAL_ASSERT_GET_MACRO(__VA_ARGS__)(LOG_, __VA_ARGS__))

// Engine-side assertion macro: Routes to ENGINE_LOG_ERROR
#define ENGINE_CORE_ASSERT(...)                                                                                        \
    ENGINE_EXPAND_MACRO(ENGINE_INTERNAL_ASSERT_GET_MACRO(__VA_ARGS__)(ENGINE_LOG_, __VA_ARGS__))
#else
#define ENGINE_ASSERT(...)
#define ENGINE_CORE_ASSERT(...)
#endif
