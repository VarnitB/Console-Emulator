// #pragma once

// #include <iostream>
// #include <sstream>
// #include <string>

// class BananaConsole;

// enum class LogLevel {
//     DEBUG,
//     INFO,
//     WARNING,
//     ERROR,
//     NONE
// };

// class BananaLogger {
// private:
//     BananaConsole *console;
//     bool loggingEnabled;
//     LogLevel minLogLevel;

//     std::string logLevelToString(LogLevel level);

// public:
//     BananaLogger(BananaConsole* console);
//     void configureLogging(bool enabled, LogLevel level = LogLevel::DEBUG);

//     template <typename... Args>
//     void log(LogLevel level, Args&&... args);
// };
