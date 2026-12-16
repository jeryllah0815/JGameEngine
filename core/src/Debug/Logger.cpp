#include "pch.h"
#include "Logger.h"

#include <spdlog/spdlog.h>
#include <spdlog/sinks/stdout_color_sinks.h>

#include <spdlog/sinks/basic_file_sink.h>
#include <spdlog/sinks/ringbuffer_sink.h>

namespace Core {
    namespace
    {
        std::shared_ptr<spdlog::sinks::ringbuffer_sink_mt> s_ConsoleSink;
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
            logger->set_pattern("%^[%T] %n: %v%$");
            logger->set_level(spdlog::level::trace);
            logger->flush_on(spdlog::level::warn);

        }
    }

    std::vector<std::string> Logger::GetRecentMessages()
    {
        if (!s_ConsoleSink)
            return {};

        auto messages = s_ConsoleSink->last_formatted();

        for (auto& message : messages)
        {
            while (!message.empty() &&
                   (message.back() == '\n' ||
                    message.back() == '\r'))
            {
                message.pop_back();
            }
        }

        return messages;
    }
}