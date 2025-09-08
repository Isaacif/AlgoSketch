#ifndef LOGGER_HPP
#define LOGGER_HPP

#include <iostream>
#include <string>
#include <chrono>
#include <ctime>
#include <format>
#include <mutex>
#include <source_location>

enum class LogLevel
{
    TRACE,
    DEBUG,
    INFO,
    WARN,
    ERROR,
    FATAL
};

class Logger
{
public:
    static Logger& Instance();

    void SetLevel(LogLevel level);
    void Log(LogLevel level, 
                  std::string_view message, 
                  const std::source_location = std::source_location::current());

private:
    Logger(){};

    std::string LevelToString(LogLevel level);
    
    LogLevel m_DefaultLevel = LogLevel::INFO;
    std::mutex m_LoggerMutex;
};

#define LOG_TRACE(msg) Logger::Instance().Log(LogLevel::TRACE, msg)
#define LOG_DEBUG(msg) Logger::Instance().Log(LogLevel::DEBUG, msg)
#define LOG_INFO(msg)  Logger::Instance().Log(LogLevel::INFO,  msg)
#define LOG_WARN(msg)  Logger::Instance().Log(LogLevel::WARN,  msg)
#define LOG_ERROR(msg) Logger::Instance().Log(LogLevel::ERROR, msg)
#define LOG_FATAL(msg) Logger::Instance().Log(LogLevel::FATAL, msg)

#endif
