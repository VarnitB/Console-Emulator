#pragma once

#include <string>
#include "bananaMemory.h"
#include "bananaCPU.h"

class BananaConsole
{
private:
    BananaMemory memory;
    BananaCPU cpu;
public:
    BananaMemory& useMemory() {
        return this->memory;
    }
    BananaCPU& useCPU() {
        return this->cpu;
    }
    BananaConsole(const std::string &filename) : memory(this, filename), cpu(this) {}
};