#ifndef CPU_H
#define CPU_H

#include "MemoryBuffer.h"

class CPU {
private:
    MemoryBuffer* memory; // Pointer to MemoryBuffer
    uint16_t registers[32]; // 32 registers (16-bit each)
    uint16_t programCounter; // 16-bit Program Counter (PC)

    // R-Type Instructions
    void executeXOR(uint8_t reg_a, uint8_t reg_b, uint8_t reg_c);
    void executeNOR(uint8_t reg_a, uint8_t reg_b, uint8_t reg_c);
    void executeJR(uint8_t reg_a);
    void executeSRL(uint8_t reg_b, uint8_t reg_c);
    void executeADD(uint8_t reg_a, uint8_t reg_b, uint8_t reg_c);
    void executeSUB(uint8_t reg_a, uint8_t reg_b, uint8_t reg_c);
    void executeOR(uint8_t reg_a, uint8_t reg_b, uint8_t reg_c);
    void executeAND(uint8_t reg_a, uint8_t reg_b, uint8_t reg_c);

    // I-Type Instructions
    void executeS8(uint8_t reg_a, uint8_t reg_b, int16_t immediate);
    void executeL16(uint8_t reg_a, uint8_t reg_b, int16_t immediate);
    void executeBEQ(uint8_t reg_a, uint8_t reg_b, int16_t immediate);
    void executeADDI(uint8_t reg_a, uint8_t reg_b, int16_t immediate);
    void executeL8U(uint8_t reg_a, uint8_t reg_b, int16_t immediate);
    void executeBNE(uint8_t reg_a, uint8_t reg_b, int16_t immediate);
    void executeJ(uint16_t immediate);
    void executeS16(uint8_t reg_a, uint8_t reg_b, int16_t immediate);

public:
    explicit CPU(MemoryBuffer* mem);
    void fetchInstruction(size_t address);
    
    // Memory operations
    uint8_t readByte(size_t address);
    uint32_t readWord(size_t address);
    void writeByte(size_t address, uint8_t value);
    void writeWord(size_t address, uint32_t value);

    void setup();


    // CPU execution functions
    void executeInstruction();
    void executeRType(uint8_t opcode, uint8_t reg_a, uint8_t reg_b, uint8_t reg_c, uint8_t func);
    void executeIType(uint8_t opcode, uint8_t reg_a, uint8_t reg_b, int16_t immediate);
};

#endif // CPU_H
