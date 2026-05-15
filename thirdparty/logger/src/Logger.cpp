/**
 * @file Logger.cc
 * @brief  The logger.
 *
 * @copyright Copyright (c) 2023
 *
 */

#include "Logger.h"

#include "LoggerImpl.h"
// #include "UtMemory.h"
#ifdef _MSC_VER
#include <cstdarg>
#endif

using std::string;
using std::vector;

#ifdef _MSC_VER
Logger::Logger() : loggerImpl_(std::unique_ptr<LoggerImpl>(new LoggerImpl())) {}
#else
Logger::Logger() : loggerImpl_(std::make_unique<LoggerImpl>()) {}
#endif

Logger::~Logger() {}

Logger &Logger::getInstance() {
    static Logger logger;

    return logger;
}

void Logger::setDefaultLogLevel(LogLevel level) { loggerImpl_->setDefaultLogLevel(level); }

void Logger::setDefaultLogFile(const string &filename) const { loggerImpl_->setDefaultLogFile(filename); }

void Logger::setLogFile(const vector<string> &moduleList, const string &logFile) const {
    loggerImpl_->setLogFile(moduleList, logFile);
}

void Logger::setLogLevel(const vector<string> &moduleList, const LogLevel consLevel, const LogLevel fileLevel) const {
    loggerImpl_->setLogLevel(moduleList, consLevel, fileLevel);
}

void Logger::setConsLogLevel(const vector<string> &moduleList, const LogLevel level) const {
    loggerImpl_->setConsLogLevel(moduleList, level);
}

void Logger::setFileLogLevel(const vector<string> &moduleList, const LogLevel level) const {
    loggerImpl_->setFileLogLevel(moduleList, level);
}

#ifdef _MSC_VER
void Logger::log(const LogLevel level, const string &module, const char *file, const uint32_t line, const string format,
                 ...) {
    va_list args;
    va_start(args, format);
    char buffer[4096];
    vsnprintf(buffer, sizeof(buffer), format.c_str(), args);

    const auto debugInfo = file != nullptr ? string(file) + ":" + std::to_string(line) : "";

    const auto modulePrintName = _convName2PrintName(module);

    const auto msg =
        debugInfo.empty() ? "[" + modulePrintName + "] " + buffer : "[" + module + "] [" + debugInfo + "] " + buffer;

    loggerImpl_->log(level, module, msg);
}
#else
void Logger::log(const LogLevel level, const string &module, const char *file, const uint32_t line,
                 const string &format, ...) {
    va_list args;
    va_start(args, format);
    char buffer[4096];
    vsnprintf(buffer, sizeof(buffer), format.c_str(), args);

    const auto debugInfo = file != nullptr ? string(file) + ":" + std::to_string(line) : "";

    const auto modulePrintName = _convName2PrintName(module);

    const auto msg =
        debugInfo.empty() ? "[" + modulePrintName + "] " + buffer : "[" + module + "] [" + debugInfo + "] " + buffer;

    loggerImpl_->log(level, module, msg);
}
#endif

string Logger::_convName2PrintName(const string &name) {
    if (name2PrintNameMap_.find(name) == name2PrintNameMap_.end()) {
        if (name.length() >= LOG_MODULE_NAME_MIN_LEN) {
            name2PrintNameMap_[name] = name;
        } else {
            const auto &nameLength = name.length();
            int left = (LOG_MODULE_NAME_MIN_LEN - nameLength) / 2;
            int right = LOG_MODULE_NAME_MIN_LEN - nameLength - left;
            string printName;
            printName.reserve(LOG_MODULE_NAME_MIN_LEN);
            printName.append(left, ' ');
            printName.append(name);
            printName.append(right, ' ');
            name2PrintNameMap_[name] = printName;
        }
    }
    return name2PrintNameMap_.at(name);
}
