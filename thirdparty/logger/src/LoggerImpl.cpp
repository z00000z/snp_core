/**
 * @file LoggerImpl.cc
 * @brief  Implementation class of logger

 * @copyright Copyright (c) 2026
 */

#include "LoggerImpl.h"

#include <fstream>
#include <iostream>

#include "spdlog/sinks/basic_file_sink.h"
#include "spdlog/sinks/stdout_color_sinks.h"

using std::string;
using std::vector;

#define LOG_SINK_NAME "multi_sink"

Logger::LoggerImpl::LoggerImpl() { _init(); }

Logger::LoggerImpl::~LoggerImpl() {
    spdlog::drop(LOG_SINK_NAME);
    spdlog::set_default_logger(nullptr);
}

void Logger::LoggerImpl::setDefaultLogLevel(LogLevel level) { defaultLevel_ = _conv2SpdLvl(level); }

void Logger::LoggerImpl::setDefaultLogFile(const string &filename) {
    defaultFile_ = filename;
    _initFileLog();
}

void Logger::LoggerImpl::setLogFile(const vector<string> &moduleList, const string &logFile) {
    // check if existed and not the same
    for (const auto &module : moduleList) {
        logFiles_[module] = logFile;
    }

    // check if has the file sink
    const auto &it = fileLogs_.find(logFile);
    if (it == fileLogs_.end()) {
        try {
            // file sink
            const auto fileSink = std::make_shared<spdlog::sinks::basic_file_sink_mt>(logFile, true);
            fileSink->set_level(defaultLevel_);
            fileSink->set_pattern(defaultPattern_);
            // record
            fileLogs_[logFile] = fileSink;
        } catch (const spdlog::spdlog_ex &ex) {
            std::cerr << "Failed initialize file sink: " << ex.what() << std::endl;
        }
    }
}

void Logger::LoggerImpl::setLogLevel(const vector<string> &moduleList, const LogLevel consLevel,
                                     const LogLevel fileLevel) {
    setConsLogLevel(moduleList, consLevel);
    setFileLogLevel(moduleList, fileLevel);
}

void Logger::LoggerImpl::setConsLogLevel(const vector<string> &moduleList, const LogLevel level) {
    for (const auto &module : moduleList) {
        consLogLevel_[module] = _conv2SpdLvl(level);
    }
}

void Logger::LoggerImpl::setFileLogLevel(const vector<string> &moduleList, const LogLevel level) {
    for (const auto &module : moduleList) {
        fileLogLevel_[module] = _conv2SpdLvl(level);
    }
}

void Logger::LoggerImpl::log(const LogLevel level, const string &module, const string &msg) {
    // console logger
    const auto consLvl = consLogLevel_.find(module) == consLogLevel_.end() ? defaultLevel_ : consLogLevel_.at(module);
    consLog_->set_level(consLvl);

    // update sinks
    vector<spdlog::sink_ptr> sinks{consLog_};

    // get file logger, if no fileLogger, will only log to console
    const auto fileLvl = fileLogLevel_.find(module) == fileLogLevel_.end() ? defaultLevel_ : fileLogLevel_.at(module);
    const auto logFile = logFiles_.find(module) == logFiles_.end() ? defaultFile_ : logFiles_.at(module);
    const auto &it = fileLogs_.find(logFile);
    if (it != fileLogs_.end()) {
        auto fileLog = fileLogs_.at(logFile);
        fileLog->set_level(fileLvl);
        sinks.emplace_back(fileLog);
    }
    logger_->sinks() = sinks;

    // output
    switch (level) {
        case LogLevel::Critical:
            logger_->critical(msg);
            break;
        case LogLevel::Error:
            logger_->error(msg);
            break;
        case LogLevel::Warning:
            logger_->warn(msg);
            break;
        case LogLevel::Info:
            logger_->info(msg);
            break;
        case LogLevel::Debug:
            logger_->debug(msg);
            break;
        case LogLevel::Trace:
            logger_->trace(msg);
            break;
    }
}

// private methods
void Logger::LoggerImpl::_init() {
    try {
        // try to create default console and file sinks
        // console sink
        consLog_ = std::make_shared<spdlog::sinks::stdout_color_sink_mt>();
        consLog_->set_level(defaultLevel_);
        consLog_->set_pattern(defaultPattern_);

        // create and register logger
        vector<spdlog::sink_ptr> sinks{consLog_};
        logger_ = std::make_shared<spdlog::logger>(LOG_SINK_NAME, sinks.begin(), sinks.end());
        logger_->set_level(spdlog::level::trace);
        logger_->flush_on(spdlog::level::trace);

        spdlog::register_logger(logger_);
        spdlog::set_default_logger(logger_);
        spdlog::flush_every(std::chrono::seconds(1));

    } catch (const spdlog::spdlog_ex &ex) {
        std::cerr << "Failed logger initialization: " << ex.what() << std::endl;
    }
}

void Logger::LoggerImpl::_initFileLog() {
    // file sink
    const auto fileSink = std::make_shared<spdlog::sinks::basic_file_sink_mt>(defaultFile_, true);
    fileSink->set_level(defaultLevel_);
    fileSink->set_pattern(defaultPattern_);
    // record
    fileLogs_[defaultFile_] = fileSink;

    logger_->sinks().emplace_back(fileSink);
}

spdlog::level::level_enum Logger::LoggerImpl::_conv2SpdLvl(const LogLevel level) {
    switch (level) {
        case LogLevel::Critical:
            return spdlog::level::level_enum::critical;
        case LogLevel::Error:
            return spdlog::level::level_enum::err;
        case LogLevel::Warning:
            return spdlog::level::level_enum::warn;
        case LogLevel::Info:
            return spdlog::level::level_enum::info;
        case LogLevel::Debug:
            return spdlog::level::level_enum::debug;
        case LogLevel::Trace:
            return spdlog::level::level_enum::trace;
        default:
            return spdlog::level::level_enum::off;
    }
}
