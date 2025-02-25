// #include "bananaLogger.h"

// BananaLogger::BananaLogger(BananaConsole* console)
//     : console(console), loggingEnabled(false), minLogLevel(LogLevel::NONE) {}

// std::string BananaLogger::logLevelToString(LogLevel level) {
//     switch (level) {
//         case LogLevel::DEBUG: return "DEBUG";
//         case LogLevel::INFO: return "INFO";
//         case LogLevel::WARNING: return "WARNING";
//         case LogLevel::ERROR: return "ERROR";
//         case LogLevel::NONE: return "NONE";
//         default: return "UNKNOWN";
//     }
// }

// void BananaLogger::configureLogging(bool enabled, LogLevel level) {
//     loggingEnabled = enabled;
//     minLogLevel = enabled ? level : LogLevel::NONE;
// }

// // Explicit Template Instantiation
// template void BananaLogger::log(LogLevel, const std::string&);
// template void BananaLogger::log(LogLevel, const char*);
// template void BananaLogger::log(LogLevel, int);
// template void BananaLogger::log(LogLevel, double);
