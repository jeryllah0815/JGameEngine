#include "pch.h"
#include "Logger.h"

#include <spdlog/spdlog.h>

#include <spdlog/sinks/basic_file_sink.h>
#include <spdlog/sinks/ringbuffer_sink.h>
#include <spdlog/pattern_formatter.h>

namespace Core {
    namespace
    {
        std::shared_ptr<spdlog::sinks::ringbuffer_sink_mt> s_ConsoleSink;
        constexpr const char* s_LogPattern = "[%T] [%n] [%l] %v";
    }
    std::shared_ptr<spdlog::logger> Logger::s_CoreLogger;
    std::shared_ptr<spdlog::logger> Logger::s_ClientLogger;

    void Logger::Init() 
    {
        if (s_CoreLogger)
            return;

        s_ConsoleSink = std::make_shared<spdlog::sinks::ringbuffer_sink_mt>(2000);
        auto fileSink = std::make_shared<spdlog::sinks::basic_file_sink_mt>(
            "logs/JGameEngine.log",
            false);

        const std::vector<spdlog::sink_ptr> sinks{
            s_ConsoleSink,
            fileSink   
        };
     
        s_CoreLogger = std::make_shared<spdlog::logger>(
            "CORE",
            sinks.begin(),
            sinks.end());

        s_ClientLogger = std::make_shared<spdlog::logger>(
            "APP",
            sinks.begin(),
            sinks.end());
        
        for (const auto& logger : {s_CoreLogger, s_ClientLogger})
        {
            logger->set_pattern(s_LogPattern);
            logger->set_level(spdlog::level::trace);
            logger->flush_on(spdlog::level::warn);

        }
    }

    std::vector<LogMessage> Logger::GetRecentMessages()
    {
        if (!s_ConsoleSink)
            return {};

        auto rawMessages = s_ConsoleSink->last_raw();

        std::vector<LogMessage> messages;
        messages.reserve(rawMessages.size());

        spdlog::pattern_formatter formatter(
            s_LogPattern,
            spdlog::pattern_time_type::local,
            "");

        for (auto& raw : rawMessages)
        {
            spdlog::memory_buf_t buffer;
            formatter.format(raw, buffer);

            messages.push_back(LogMessage{
                raw.level,
                std::string(buffer.data(), buffer.size())
            });
        }

        return messages;
    }
}