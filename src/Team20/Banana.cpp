#include <iostream>
#include "cpu/cpu.h"
#include "cpu/MemoryBuffer.h"

class Banana {
private:
    MemoryBuffer memory;
    CPU cpu;

public:
    Banana(size_t memorySize) : memory(memorySize), cpu(&memory) {}

    bool loadProgram(const std::string& filename) {
        return memory.readFile(filename);
    }

    void run() {
        cpu.setup();
        // while (true) {
        std::cout << std::hex << memory.readWord(0x81f0) << std::endl;

            cpu.executeInstruction();
            cpu.executeInstruction();
            cpu.executeInstruction();
        // }
    }
};

int main(int argc, char* argv[]) {
    if (argc != 2) {
        std::cerr << "Usage: " << argv[0] << " <slug_file>" << std::endl;
        return 1;
    }

    Banana emulator(0x10000); // 64KB Memory
    if (!emulator.loadProgram(argv[1])) {
        std::cerr << "Failed to load program." << std::endl;
        return 1;
    }

    emulator.run();
    return 0;
}
