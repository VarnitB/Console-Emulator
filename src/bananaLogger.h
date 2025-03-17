#pragma once

#include <iostream>
#include <sstream>
#include <string>

class BananaConsole;

enum class LogLevel { DEBUG, INFO, WARNING, ERROR, NONE };

class BananaLogger {
 private:
  BananaConsole *console;
  bool loggingEnabled;
  LogLevel minLogLevel;

  std::string logLevelToString(LogLevel level);

 public:
  BananaLogger(BananaConsole *console, bool enabled = true,
               LogLevel level = LogLevel::DEBUG);
  //   void configureLogging(bool enabled, LogLevel level = LogLevel::DEBUG);

  void setLogLevel(LogLevel level);

  void setLogging(bool enabled);

  void log(LogLevel level, const std::string &message);
};
