#ifndef BANANAMEM_H
#define BANANAMEM_H

#include <array>
#include <cstdint>
#include <stdexcept>
#include <iostream>

class BananaMem {
private:
    static constexpr size_t MEM_SIZE = 0xFFFF; // Total memory size (64KB)
    std::array<uint8_t, MEM_SIZE> memory;     // Memory array (byte-addressable)

public:
    BananaMem();

    // Read methods
    uint8_t read1Byte(uint16_t address) const;
    uint16_t read2Bytes(uint16_t address) const;
    uint32_t read4Bytes(uint16_t address) const;

    // Write methods
    void write1Byte(uint16_t address, uint8_t value);
    void write2Bytes(uint16_t address, uint16_t value);
    void write4Bytes(uint16_t address, uint32_t value);

    // Debugging
    void printMemory(uint16_t start, uint16_t end) const;
};

#endif // BANANAMEM_H
