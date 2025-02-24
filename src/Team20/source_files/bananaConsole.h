#pragma once

#include <string>

#include "bananaCPU.h"
#include "bananaMemory.h"
// #include "bananaLogger.h"

class BananaConsole {
 private:
  BananaMemory memory;
  BananaCPU cpu;
  // BananaLogger logger;
 public:
  BananaMemory& useMemory() { return this->memory; }
  BananaCPU& useCPU() { return this->cpu; }
  // BananaLogger& useLogger() {
  //     return this->logger;
  // }
  BananaConsole(const std::string& filename)
      : memory(this, filename), cpu(this) {}
  // BananaConsole(const std::string &filename) : memory(this, filename),
  // cpu(this), logger(this) {}
};