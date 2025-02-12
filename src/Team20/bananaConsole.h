#pragma once

#include <string>
#include "bananaMemory.h"
#include "bananaCPU.h"
// #include "bananaLogger.h"

class BananaConsole
{
private:
    BananaMemory memory;
    BananaCPU cpu;
    // BananaLogger logger;
public:
    BananaMemory& useMemory() {
        return this->memory;
    }
    BananaCPU& useCPU() {
        return this->cpu;
    }
    // BananaLogger& useLogger() {
    //     return this->logger;
    // }
    BananaConsole(const std::string &filename) : memory(this, filename), cpu(this) {}
    // BananaConsole(const std::string &filename) : memory(this, filename), cpu(this), logger(this) {}
};