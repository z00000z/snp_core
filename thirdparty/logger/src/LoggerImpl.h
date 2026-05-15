/**
 * @file LoggerImpl.h
 * @brief  Implementation class of logger

 * @copyright Copyright (c) 2026
 */

#pragma once

#include <spdlog/sinks/basic_file_sink.h>
#include <spdlog/sinks/stdout_color_sinks.h>

#include <unordered_map>
#include <unordered_set>

#include "Logger.h"
#include "spdlog/spdlog.h"

class Logger::LoggerImpl {
   public:
    LoggerImpl();
    ~LoggerImpl();

   public:
    void setDefaultLogLevel(LogLevel level);
    void setDefaultLogFile(const std::string &filename);
    void setLogFile(const std::vector<std::string> &moduleList, const std::string &logFile);
    void setLogLevel(const std::vector<std::string> &moduleList, LogLevel consLevel, LogLevel fileLevel);
    void setConsLogLevel(const std::vector<std::string> &moduleList, LogLevel level);
    void setFileLogLevel(const std::vector<std::string> &moduleList, LogLevel level);

    void log(LogLevel level, const std::string &module, const std::string &msg);

   private:
    void _init();
    void _initFileLog();
    spdlog::level::level_enum _conv2SpdLvl(LogLevel level);

   private:
    std::shared_ptr<spdlog::logger> logger_;
    std::shared_ptr<spdlog::sinks::stdout_color_sink_mt> consLog_;
    std::unordered_map<std::string, std::shared_ptr<spdlog::sinks::basic_file_sink_mt>> fileLogs_;

    spdlog::level::level_enum defaultLevel_{spdlog::level::warn};
    std::string defaultFile_;
    std::string defaultPattern_{"%^[%=8l]%$ [%Y-%m-%d %H:%M:%S] %v"};
    std::string defaultDebugPattern_{"%^[%=8l]%$ [%Y-%m-%d %H:%M:%S] $v"};
    std::unordered_map<std::string, spdlog::level::level_enum> consLogLevel_;
    std::unordered_map<std::string, spdlog::level::level_enum> fileLogLevel_;
    std::unordered_map<std::string, std::string> logFiles_;
};
