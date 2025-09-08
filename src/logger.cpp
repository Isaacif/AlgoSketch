#include "../include/utils/logger.hpp"

Logger& Logger::Instance()
{
    static Logger s_Instance;
    return s_Instance;
}

void Logger::SetLevel(LogLevel level)
{
    m_DefaultLevel = level;
}

void Logger::Log(LogLevel level, 
                 std::string_view message,
                 const std::source_location location)
{
    if(level < m_DefaultLevel)
    {
        return;
    }

    std::scoped_lock lock(m_LoggerMutex);

    auto timeNow = std::chrono::system_clock::now();

    std::string levelStr = LevelToString(level);
    std::string formatted = std::format(
        "[{:%Y-%m-%d %H:%M:%S}] [{}] {}:{}:{} - {}\n",
        timeNow,
        levelStr,
        location.file_name(),
        location.line(),
        location.function_name(),
        message
    );
    std::cout << formatted;

}

std::string Logger::LevelToString(LogLevel level)
{
    switch (level) 
    {
        case LogLevel::TRACE: return "TRACE";
        case LogLevel::DEBUG: return "DEBUG";
        case LogLevel::INFO:  return "INFO";
        case LogLevel::WARN:  return "WARN";
        case LogLevel::ERROR: return "ERROR";
        case LogLevel::FATAL: return "FATAL";
    }

    return "UNKOWN";
}


