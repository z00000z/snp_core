/**
 * @file Logger.h
 * @brief  The logger.
 * @revision
 * @copyright Copyright (c) 2026
 *
 */

#pragma once

#include <memory>
#include <string>
#include <unordered_map>
#include <vector>


enum class LogLevel : unsigned int { Trace = 0, Debug, Info, Warning, Error, Critical };

#define MODULE "BTDLogger"

#define LOG_TRACE(...) Logger::getInstance().log(LogLevel::Trace, MODULE, __FILE__, __LINE__, __VA_ARGS__)
#define LOG_DEBUG(...) Logger::getInstance().log(LogLevel::Debug, MODULE, __FILE__, __LINE__, __VA_ARGS__)
#define LOG_INFO(...) Logger::getInstance().log(LogLevel::Info, MODULE, nullptr, 0, __VA_ARGS__)
#define LOG_WARN(...) Logger::getInstance().log(LogLevel::Warning, MODULE, nullptr, 0, __VA_ARGS__)
#define LOG_ERROR(...) Logger::getInstance().log(LogLevel::Error, MODULE, nullptr, 0, __VA_ARGS__)
#define LOG_CRITICAL(...) Logger::getInstance().log(LogLevel::Critical, MODULE, nullptr, 0, __VA_ARGS__)

#define LOGM_TRACE(M, ...) Logger::getInstance().log(LogLevel::Trace, M, __FILE__, __LINE__, __VA_ARGS__)
#define LOGM_DEBUG(M, ...) Logger::getInstance().log(LogLevel::Debug, M, __FILE__, __LINE__, __VA_ARGS__)
#define LOGM_INFO(M, ...) Logger::getInstance().log(LogLevel::Info, M, nullptr, 0, __VA_ARGS__)
#define LOGM_WARN(M, ...) Logger::getInstance().log(LogLevel::Warning, M, nullptr, 0, __VA_ARGS__)
#define LOGM_ERROR(M, ...) Logger::getInstance().log(LogLevel::Error, M, nullptr, 0, __VA_ARGS__)
#define LOGM_CRITICAL(M, ...) Logger::getInstance().log(LogLevel::Critical, M, nullptr, 0, __VA_ARGS__)

#define LOG_MODULE_NAME_MIN_LEN 12

class  Logger {
   public:
    Logger(const Logger &) = delete;
    Logger &operator=(const Logger &) = delete;

   public:
    static Logger &getInstance();

    // other setting APIs
    void setDefaultLogLevel(LogLevel level);
    void setDefaultLogFile(const std::string &filename) const;
    void setLogFile(const std::vector<std::string> &moduleList, const std::string &logFile) const;
    void setLogLevel(const std::vector<std::string> &moduleList, LogLevel consLevel, LogLevel fileLevel) const;
    void setConsLogLevel(const std::vector<std::string> &moduleList, LogLevel level) const;
    void setFileLogLevel(const std::vector<std::string> &moduleList, LogLevel level) const;

#ifdef _MSC_VER
    void log(LogLevel level, const std::string &module, const char *file, uint32_t line, const std::string format, ...);
#else
    void log(LogLevel level, const std::string &module, const char *file, uint32_t line, const std::string &format,
             ...);
#endif

   private:
    Logger();
    ~Logger();

    std::string _convName2PrintName(const std::string &name);

    // forward declaration
    class LoggerImpl;
    std::unique_ptr<LoggerImpl> loggerImpl_;
    std::unordered_map<std::string, std::string> name2PrintNameMap_;
};
