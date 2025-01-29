#include "BananaMem.h"

// Constructor: Initialize memory to 0
BananaMem::BananaMem() {
    memory.fill(0);
}

// Read 1 byte from memory
uint8_t BananaMem::read1Byte(uint16_t address) const {
    if (address >= MEM_SIZE) {
        throw std::out_of_range("Address out of bounds");
    }
    return memory[address];
}

// Read 2 bytes from memory (big-endian)
uint16_t BananaMem::read2Bytes(uint16_t address) const {
    if (address + 1 >= MEM_SIZE) {
        throw std::out_of_range("Address out of bounds");
    }
    return (memory[address] << 8) | memory[address + 1];
}

// Read 4 bytes from memory (big-endian)
uint32_t BananaMem::read4Bytes(uint16_t address) const {
    if (address + 3 >= MEM_SIZE) {
        throw std::out_of_range("Address out of bounds");
    }
    return (memory[address] << 24) | (memory[address + 1] << 16) |
           (memory[address + 2] << 8) | memory[address + 3];
}

// Write 1 byte to memory
void BananaMem::write1Byte(uint16_t address, uint8_t value) {
    if (address >= MEM_SIZE) {
        throw std::out_of_range("Address out of bounds");
    }
    memory[address] = value;
}

// Write 2 bytes to memory (big-endian)
void BananaMem::write2Bytes(uint16_t address, uint16_t value) {
    if (address + 1 >= MEM_SIZE) {
        throw std::out_of_range("Address out of bounds");
    }
    memory[address] = (value >> 8) & 0xFF;   // High byte
    memory[address + 1] = value & 0xFF;      // Low byte
}

// Write 4 bytes to memory (big-endian)
void BananaMem::write4Bytes(uint16_t address, uint32_t value) {
    if (address + 3 >= MEM_SIZE) {
        throw std::out_of_range("Address out of bounds");
    }
    memory[address] = (value >> 24) & 0xFF;  // Byte 3
    memory[address + 1] = (value >> 16) & 0xFF; // Byte 2
    memory[address + 2] = (value >> 8) & 0xFF;  // Byte 1
    memory[address + 3] = value & 0xFF;         // Byte 0
}

// Debugging: Print a range of memory
void BananaMem::printMemory(uint16_t start, uint16_t end) const {
    if (start > end || end >= MEM_SIZE) {
        throw std::out_of_range("Invalid memory range");
    }
    for (uint16_t i = start; i <= end; ++i) {
        std::cout << "Address 0x" << std::hex << i << ": 0x"
                  << static_cast<int>(memory[i]) << std::endl;
    }
}
