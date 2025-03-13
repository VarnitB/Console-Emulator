#include <chrono>
#include <iostream>
#include <thread>

#include "bananaConsole.h"

// How to RUN
// make
// ./build/banana

int main(int argc, char* argv[]) {
  if (argc < 2) {
    std::cerr << "Usage: " << argv[0] << " <path_to_slug_file>" << std::endl;
    return 1;
  }

  std::string filePath = argv[1];

  // std::cout << "Comemnt 1" << std::endl;

  BananaConsole c(filePath);
  // c.useLogger().log(LogLevel::DEBUG, "debug 1 should show");
  // c.useLogger().log(LogLevel::DEBUG, "debug 2 should show");
  // c.useLogger().setLogging(false);
  // c.useLogger().log(LogLevel::DEBUG, "debug 3 shouldnt show");
  // c.useLogger().setLogging(true);
  // c.useLogger().setLogLevel(LogLevel::INFO);
  // c.useLogger().log(LogLevel::DEBUG, "debug 4 shouldnt show");
  // c.useLogger().log(LogLevel::INFO, "debug 5 SHOULD show");
  // c.useLogger().log(LogLevel::WARNING, "debug 6 SHOULD show");

  c.run();

  return 0;
}