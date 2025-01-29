#include "cpu.h"
#include <iostream>

// Constructor: Initialize CPU with memory reference
CPU::CPU(BananaMem* mem) : memory(mem), programCounter(0x0000) {}

// Get the current value of the Program Counter
uint16_t CPU::getProgramCounter() const {
    return programCounter;
}

// Set the value of the Program Counter
void CPU::setProgramCounter(uint16_t value) {
    programCounter = value;
}

// Fetch 1-byte instruction from memory
uint8_t CPU::fetchInstructionByte(uint16_t address) {
    return memory->read1Byte(address);
}

// Execute an instruction (stub for now)
void CPU::executeInstruction() {
    uint16_t pc = getProgramCounter(); // Get PC
    uint8_t instruction = fetchInstructionByte(pc);

    std::cout << "Fetched instruction: 0x" << std::hex
              << static_cast<int>(instruction) << std::endl;

    setProgramCounter(pc + 1); // Increment PC (for 1-byte instruction)
}
