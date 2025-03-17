#pragma once

#include <string>

#include "bananaCPU.h"
#include "bananaMemory.h"
#include "bananaGPU.h"
#include "bananaLogger.h"

class BananaConsole {
 private:
  BananaMemory memory;
  BananaCPU cpu;
  BananaGPU gpu;
  BananaLogger logger;
 public:
  BananaMemory& useMemory() { return this->memory; }
  BananaCPU& useCPU() { return this->cpu; }
  BananaGPU& useGPU() { return this->gpu; }
  BananaLogger& useLogger() { return this->logger; }
  void run();

  BananaConsole(const std::string& filename)
      : memory(this, filename), cpu(this), gpu(), logger(this) {
    // Connect GPU to memory
    gpu.setMemory(&memory);
  }
  
  // Add destructor to ensure proper shutdown
  ~BananaConsole() {
    // Nothing specific needed here as components handle their own cleanup
  }
};