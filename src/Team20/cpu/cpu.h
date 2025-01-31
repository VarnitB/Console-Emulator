#ifndef CPU_H
#define CPU_H

#include "MemoryBuffer.h"

class CPU {
private:
    MemoryBuffer* memory; // Pointer to MemoryBuffer
    uint16_t registers[32]; // 32 registers (16-bit each)
    uint16_t programCounter; // 16-bit Program Counter (PC)

public:
    explicit CPU(MemoryBuffer* mem);
    void fetchInstruction(size_t address);
    
    // Memory operations
    uint8_t readByte(size_t address);
    uint32_t readWord(size_t address);
    void writeByte(size_t address, uint8_t value);
    void writeWord(size_t address, uint32_t value);

    // CPU execution functions
    void executeInstruction();
    void executeRType(uint8_t opcode, uint8_t reg_a, uint8_t reg_b, uint8_t reg_c, uint8_t func);
    void executeIType(uint8_t opcode, uint8_t reg_a, uint8_t reg_b, int16_t immediate);
};

#endif // CPU_H
