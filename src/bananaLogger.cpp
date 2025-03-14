#include "bananaLogger.h"

BananaLogger::BananaLogger(BananaConsole* console, bool enabled, LogLevel level)
    : console(console), loggingEnabled(enabled), minLogLevel(enabled ? level : LogLevel::NONE) {}

std::string BananaLogger::logLevelToString(LogLevel level) {
  switch (level) {
    case LogLevel::DEBUG:
      return "DEBUG";
    case LogLevel::INFO:
      return "INFO";
    case LogLevel::WARNING:
      return "WARNING";
    case LogLevel::ERROR:
      return "ERROR";
    case LogLevel::NONE:
      return "NONE";
    default:
      return "UNKNOWN";
  }
}

void BananaLogger::setLogLevel(LogLevel level) {
  minLogLevel = level;
}

void BananaLogger::setLogging(bool enabled) {
  loggingEnabled = enabled;
}

void BananaLogger::log(LogLevel level, const std::string &message) {
    if (!loggingEnabled || level < minLogLevel) {
        return;
    }
    std::cout << "[" << logLevelToString(level) << "] " << message << std::endl;
}
