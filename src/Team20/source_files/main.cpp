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
  // std::cout << "Loading SLUG file: " << filePath << std::endl;

  BananaConsole c(filePath);

  // std::cout << "Initializing CPU..." << std::endl;
  c.run();

  return 0;
}