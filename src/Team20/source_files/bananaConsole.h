#pragma once

#include <string>

#include "bananaCPU.h"
#include "bananaMemory.h"
#include "gpu/bananaGPU.h"
// #include "bananaLogger.h"

class BananaConsole {
 private:
  BananaMemory memory;
  BananaCPU cpu;
  BananaGPU gpu;
  // BananaLogger logger;
 public:
  
  BananaMemory& useMemory() { return this->memory; }
  BananaCPU& useCPU() { return this->cpu; }
  BananaGPU& useGPU() { return this->gpu; }
  void run();
  // BananaLogger& useLogger() {
  //     return this->logger;
  // }


  BananaConsole(const std::string& filename)
      : memory(this, filename), cpu(this), gpu() {
    // Connect GPU to memory
    gpu.setMemory(&memory);
  }
  // BananaConsole(const std::string &filename) : memory(this, filename),
  // cpu(this), logger(this) {}
};