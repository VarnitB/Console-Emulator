#include "cpu.h"

CPU::CPU(MemoryBuffer* mem) : memory(mem), programCounter(0x8000) {
    for (int i = 0; i < 32; i++) {
        registers[i] = 0;
    }
}

void CPU::fetchInstruction(size_t address) {
    std::vector<uint8_t> instruction = memory->getBytes(address, 4); // Fetch 4 bytes
    if (instruction.size() < 4) {
        std::cerr << "Error: Unable to fetch full instruction.\n";
        return;
    }

    std::cout << "Fetched Instruction (hex): ";
    for (uint8_t byte : instruction) {
        std::cout << std::hex << static_cast<int>(byte) << " ";
    }
    std::cout << "\n";
}

// Read 1 byte from memory
uint8_t CPU::readByte(size_t address) {
    std::vector<uint8_t> data = memory->getBytes(address, 1);
    if (data.empty()) {
        std::cerr << "Error: Failed to read byte at address " << address << "\n";
        return 0;
    }
    return data[0];
}

// Read 4 bytes (word) from memory
uint32_t CPU::readWord(size_t address) {
    std::vector<uint8_t> data = memory->getBytes(address, 4);
    if (data.size() < 4) {
        std::cerr << "Error: Failed to read word at address " << address << "\n";
        return 0;
    }
    return (data[0] << 24) | (data[1] << 16) | (data[2] << 8) | data[3]; // Convert bytes to 32-bit word
}

// Write 1 byte to memory
void CPU::writeByte(size_t address, uint8_t value) {
    std::vector<uint8_t> byteData;
    byteData.push_back(value);
    memory->writeBytes(address, byteData);
}

// Write 4 bytes (word) to memory
void CPU::writeWord(size_t address, uint32_t value) {
    std::vector<uint8_t> wordData;
    wordData.push_back(static_cast<uint8_t>((value >> 24) & 0xFF));
    wordData.push_back(static_cast<uint8_t>((value >> 16) & 0xFF));
    wordData.push_back(static_cast<uint8_t>((value >> 8) & 0xFF));
    wordData.push_back(static_cast<uint8_t>(value & 0xFF));

    memory->writeBytes(address, wordData);
}