#include "pch.h"
#include "Logger.h"

#include <spdlog/spdlog.h>
#include <deque>
#include <mutex>

#include <spdlog/sinks/base_sink.h>
#include <spdlog/sinks/basic_file_sink.h>
#include <spdlog/pattern_formatter.h>

namespace Core 
{
    namespace
    {
        constexpr const char* s_LogPattern = "[%T] [%n] [%l] %v";
        class ConsoleSink final : public spdlog::sinks::base_sink<std::mutex>
        {
        public:
            std::vector<LogMessage> GetMessages()
            {
                std::lock_guard<std::mutex> lock(mutex_);

                return std::vector<LogMessage>(m_Messages.begin(), m_Messages.end());
            }

            void Clear()
            {
                std::lock_guard<std::mutex> lock(mutex_);
                m_Messages.clear();
            }

        protected:
            void sink_it_(const spdlog::details::log_msg& message) override
            {
                // base_sink already holds mutex_ here.
                spdlog::memory_buf_t buffer;
                m_Formatter.format(message, buffer);

                m_Messages.push_back(LogMessage{
                    m_NextID++,
                    message.level,
                    std::string(buffer.data(), buffer.size())
                });

                if (m_Messages.size() > 2000)
                    m_Messages.pop_front();
            }

            void flush_() override { }

        private:
            spdlog::pattern_formatter m_Formatter{
                s_LogPattern,
                spdlog::pattern_time_type::local,
                ""
            };

            std::deque<LogMessage> m_Messages;
            uint64_t m_NextID = 1;
        };

        std::shared_ptr<ConsoleSink> s_ConsoleSink;
    }
    std::shared_ptr<spdlog::logger> Logger::s_CoreLogger;
    std::shared_ptr<spdlog::logger> Logger::s_ClientLogger;

    void Logger::Init() 
    {
        if (s_CoreLogger)
            return;

        s_ConsoleSink = std::make_shared<ConsoleSink>();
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

    void Logger::ClearRecentMessages()
    {
        if(s_ConsoleSink)
            s_ConsoleSink->Clear();
    }

    std::vector<LogMessage> Logger::GetRecentMessages()
    {
        if (!s_ConsoleSink)
            return {};

        return s_ConsoleSink->GetMessages();
    }
}