#include "cpu.h"

CPU::CPU(MemoryBuffer* mem) : memory(mem) {
    for (int i = 0; i < 32; i++) {
        registers[i] = 0; // Initialize all registers to 0
    }
    registers[29] = 0x6100; // Stack Pointer starts at 0x6100

    // Load the setup() function address from memory at 0x81E0         NOT SURE IF PC SHOULD BE INITIALIZED TO THE VALUE AT 0x81E0 OR 0x81E0 ITSELF
    programCounter = memory->readWord(0x81E0);
    
    // Load the setup() function address from memory at 0x81E0
    programCounter = memory->readWord(0x81E0);

    // If setup address is invalid, reset to 0x8000
    if (programCounter < 0x8000 || programCounter >= 0x10000) {
        std::cerr << "Warning: Invalid setup address. Resetting PC to 0x8000.\n";
        programCounter = 0x8000;
    }

    std::cout << "Program Counter initialized to: 0x" << std::hex << programCounter << "\n";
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

void CPU::executeInstruction() {
    if (programCounter < 0x8000 || programCounter >= 0x10000) {
        std::cerr << "Error: PC out of valid range (PC = " << std::hex << programCounter << ")\n";
        return;
    }

    uint32_t instruction = readWord(programCounter);
    programCounter += 4; // Move to next instruction

    uint8_t opcode = (instruction >> 26) & 0x3F;
    uint8_t reg_a = (instruction >> 21) & 0x1F;
    uint8_t reg_b = (instruction >> 16) & 0x1F;
    uint8_t reg_c = (instruction >> 11) & 0x1F;
    uint8_t func = instruction & 0x3F;
    int16_t immediate = instruction & 0xFFFF;

    if (opcode == 38) {
        executeRType(opcode, reg_a, reg_b, reg_c, func);
    } else {
        executeIType(opcode, reg_a, reg_b, immediate);
    }
}


void CPU::executeRType(uint8_t opcode, uint8_t reg_a, uint8_t reg_b, uint8_t reg_c, uint8_t func) {
    switch (func) {
        case 0:  // XOR
            registers[reg_c] = registers[reg_a] ^ registers[reg_b];
            break;
        case 3:  // NOR
            registers[reg_c] = ~(registers[reg_a] | registers[reg_b]);
            break;
        case 19: // Jump Register (JR)
            programCounter = registers[reg_a];
            break;
        case 31: // Shift Right Logical (SRL)
            registers[reg_c] = (uint16_t)(registers[reg_b] >> 1);
            break;
        case 38: // ADD
            registers[reg_c] = registers[reg_a] + registers[reg_b];
            break;
        case 41: // SUB
            registers[reg_c] = registers[reg_a] - registers[reg_b];
            break;
        case 60: // OR
            registers[reg_c] = registers[reg_a] | registers[reg_b];
            break;
        case 63: // AND
            registers[reg_c] = registers[reg_a] & registers[reg_b];
            break;
        default:
            std::cerr << "Unknown R-Type instruction: " << (int)func << "\n";
            break;
    }
}

void CPU::executeIType(uint8_t opcode, uint8_t reg_a, uint8_t reg_b, int16_t immediate) {
    switch (opcode) {
        case 0:  // Store Byte (S8)
            writeByte(registers[reg_a] + immediate, registers[reg_b] & 0xFF);
            break;
        case 36: // Load 16-bit Word (L16)
            registers[reg_b] = readWord(registers[reg_a] + immediate);
            break;
        case 37: // Branch On Equal (BEQ)
            if (registers[reg_a] == registers[reg_b]) {
                programCounter += 4 + (immediate * 4);
            }
            break;
        case 51: // Add Immediate (ADDI)
            registers[reg_b] = registers[reg_a] + immediate;
            break;
        case 52: // Load Byte Unsigned (L8U)
            registers[reg_b] = readByte(registers[reg_a] + immediate);
            break;
        case 58: // Branch On Not Equal (BNE)
            if (registers[reg_a] != registers[reg_b]) {
                programCounter += 4 + (immediate * 4);
            }
            break;
        case 59: // Jump (J)
            programCounter = immediate * 4;
            break;
        case 61: // Store 16-bit Word (S16)
            writeWord(registers[reg_a] + immediate, registers[reg_b]);
            break;
        default:
            std::cerr << "Unknown I-Type instruction: " << (int)opcode << "\n";
            break;
    }
}

