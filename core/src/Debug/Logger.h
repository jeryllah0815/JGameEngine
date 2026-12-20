#pragma once

#include <cstdint>
#include <memory>
#include <string>
#include <vector>
#include <spdlog/spdlog.h>

#include "Core/Export.h"

// ── Engine-side macros ──────────────────────────────────────────
#define ENGINE_LOG_TRACE(...)    ::Core::Logger::GetCoreLogger()->trace(__VA_ARGS__)
#define ENGINE_LOG_INFO(...)     ::Core::Logger::GetCoreLogger()->info(__VA_ARGS__)
#define ENGINE_LOG_WARN(...)     ::Core::Logger::GetCoreLogger()->warn(__VA_ARGS__)
#define ENGINE_LOG_ERROR(...)    ::Core::Logger::GetCoreLogger()->error(__VA_ARGS__)
#define ENGINE_LOG_CRITICAL(...) ::Core::Logger::GetCoreLogger()->critical(__VA_ARGS__)

// ── Game-side macros ────────────────────────────────────────────
#define LOG_TRACE(...)           ::Core::Logger::GetClientLogger()->trace(__VA_ARGS__)
#define LOG_INFO(...)            ::Core::Logger::GetClientLogger()->info(__VA_ARGS__)
#define LOG_WARN(...)            ::Core::Logger::GetClientLogger()->warn(__VA_ARGS__)
#define LOG_ERROR(...)           ::Core::Logger::GetClientLogger()->error(__VA_ARGS__)
#define LOG_CRITICAL(...)        ::Core::Logger::GetClientLogger()->critical(__VA_ARGS__)

namespace Core
{
    struct LogMessage
    {
        uint64_t ID = 0;
        spdlog::level::level_enum Level = spdlog::level::info;
        std::string Text;
    };

    class CORE_API Logger
    {
    public:
        static void Init();

        static const std::shared_ptr<spdlog::logger>& GetCoreLogger() { return s_CoreLogger; }
        static const std::shared_ptr<spdlog::logger>& GetClientLogger() { return s_ClientLogger; }

        static void ClearRecentMessages();
        static std::vector<LogMessage> GetRecentMessages();
    private:
        static std::shared_ptr<spdlog::logger> s_CoreLogger;
        static std::shared_ptr<spdlog::logger> s_ClientLogger;
    };
}
