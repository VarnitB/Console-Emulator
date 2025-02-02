#include "cpu.h"

CPU::CPU(MemoryBuffer* mem) : memory(mem) {
    for (int i = 0; i < 32; i++) {
        registers[i] = 0;
    }
    registers[29] = 0x6100; // Stack Pointer

    // Read setup() function address from 0x81E0
    programCounter = 0x8000;

    // if (programCounter < 0x8000 || programCounter >= 0x10000) {
    //     std::cerr << "Warning: Invalid setup address. Resetting PC to 0x8000.\n";
    //     programCounter = 0x8000;
    // }

    std::cout << "Program Counter initialized to: 0x" << std::hex << programCounter << "\n";
}

void CPU::setup() {
    programCounter = memory->readWord(0x81E0);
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
    // std::cout << "instruction" << instruction << std::endl;
    programCounter += 4; // Move to next instruction

    uint8_t opcode = (instruction >> 26) & 0x3F;
    uint8_t reg_a = (instruction >> 21) & 0x1F;
    uint8_t reg_b = (instruction >> 16) & 0x1F;
    uint8_t reg_c = (instruction >> 11) & 0x1F;
    uint8_t func = instruction & 0x3F;
    int16_t immediate = instruction & 0xFFFF;

    // std::cout << 
    // "opcode: "  << opcode << ", " <<
    // "reg_a: "  << reg_a << ", " <<
    // "reg_b: "  << reg_b << ", " <<
    // "reg_c: "  << reg_c << ", " <<
    // "func: "  << func << ", " <<
    // "immediate: "  << immediate << ", " << std::endl;

    if (opcode == 38) {
        executeRType(opcode, reg_a, reg_b, reg_c, func);
    } else {
        executeIType(opcode, reg_a, reg_b, immediate);
    }
}


// R Type
void CPU::executeXOR(uint8_t reg_a, uint8_t reg_b, uint8_t reg_c) {
    registers[reg_c] = registers[reg_a] ^ registers[reg_b];
    std::cout << "executeXOR running" << std::endl;
}

void CPU::executeNOR(uint8_t reg_a, uint8_t reg_b, uint8_t reg_c) {
    registers[reg_c] = ~(registers[reg_a] | registers[reg_b]);
    std::cout << "executeNOR running" << std::endl;
}

void CPU::executeJR(uint8_t reg_a) {
    programCounter = registers[reg_a];
    std::cout << "executeJR running, reg_a: " << reg_a << std::endl;
}

void CPU::executeSRL(uint8_t reg_b, uint8_t reg_c) {
    registers[reg_c] = static_cast<uint16_t>(registers[reg_b] >> 1);
    std::cout << "executeSRL running" << std::endl;
}

void CPU::executeADD(uint8_t reg_a, uint8_t reg_b, uint8_t reg_c) {
    registers[reg_c] = registers[reg_a] + registers[reg_b];
    std::cout << "executeADD running" << std::endl;
}

void CPU::executeSUB(uint8_t reg_a, uint8_t reg_b, uint8_t reg_c) {
    registers[reg_c] = registers[reg_a] - registers[reg_b];
    std::cout << "executeSUB running" << std::endl;
}

void CPU::executeOR(uint8_t reg_a, uint8_t reg_b, uint8_t reg_c) {
    registers[reg_c] = registers[reg_a] | registers[reg_b];
    std::cout << "executeOR running" << std::endl;
}

void CPU::executeAND(uint8_t reg_a, uint8_t reg_b, uint8_t reg_c) {
    registers[reg_c] = registers[reg_a] & registers[reg_b];
    std::cout << "executeAND running" << std::endl;
}


// I Type
void CPU::executeS8(uint8_t reg_a, uint8_t reg_b, int16_t immediate) {
    writeByte(registers[reg_a] + immediate, registers[reg_b] & 0xFF);
    std::cout << "executeS8 running" << std::endl;
}

void CPU::executeL16(uint8_t reg_a, uint8_t reg_b, int16_t immediate) {
    registers[reg_b] = readWord(registers[reg_a] + immediate);
    std::cout << "executeL16 running" << std::endl;
}

void CPU::executeBEQ(uint8_t reg_a, uint8_t reg_b, int16_t immediate) {
    if (registers[reg_a] == registers[reg_b]) {
        programCounter += 4 + (immediate * 4);
    }
    std::cout << "executeBEQ running" << std::endl;
}

void CPU::executeADDI(uint8_t reg_a, uint8_t reg_b, int16_t immediate) {
    registers[reg_b] = registers[reg_a] + immediate;
    std::cout << "executeADDI running" << std::endl;
}

void CPU::executeL8U(uint8_t reg_a, uint8_t reg_b, int16_t immediate) {
    registers[reg_b] = readByte(registers[reg_a] + immediate);
    std::cout << "executeL8U running" << std::endl;
}

void CPU::executeBNE(uint8_t reg_a, uint8_t reg_b, int16_t immediate) {
    if (registers[reg_a] != registers[reg_b]) {
        programCounter += 4 + (immediate * 4);
    }
    std::cout << "executeBNE running" << std::endl;
}

void CPU::executeJ(uint16_t immediate) {
    programCounter = immediate * 4;
    std::cout << "executeJ running" << std::endl;

}

void CPU::executeS16(uint8_t reg_a, uint8_t reg_b, int16_t immediate) {
    writeWord(registers[reg_a] + immediate, registers[reg_b]);
    std::cout << "executeS16 running" << std::endl;
}



// Executing types
void CPU::executeRType(uint8_t opcode, uint8_t reg_a, uint8_t reg_b, uint8_t reg_c, uint8_t func) {
    switch (func) {
        case 0:  executeXOR(reg_a, reg_b, reg_c); break;
        case 3:  executeNOR(reg_a, reg_b, reg_c); break;
        case 19: executeJR(reg_a); break;
        case 31: executeSRL(reg_b, reg_c); break;
        case 38: executeADD(reg_a, reg_b, reg_c); break;
        case 41: executeSUB(reg_a, reg_b, reg_c); break;
        case 60: executeOR(reg_a, reg_b, reg_c); break;
        case 63: executeAND(reg_a, reg_b, reg_c); break;
        default:
            std::cerr << "Unknown R-Type instruction: " << static_cast<int>(func) << "\n";
            break;
    }
}

void CPU::executeIType(uint8_t opcode, uint8_t reg_a, uint8_t reg_b, int16_t immediate) {
    switch (opcode) {
        case 0:  executeS8(reg_a, reg_b, immediate); break;
        case 36: executeL16(reg_a, reg_b, immediate); break;
        case 37: executeBEQ(reg_a, reg_b, immediate); break;
        case 51: executeADDI(reg_a, reg_b, immediate); break;
        case 52: executeL8U(reg_a, reg_b, immediate); break;
        case 58: executeBNE(reg_a, reg_b, immediate); break;
        case 59: executeJ(immediate); break;
        case 61: executeS16(reg_a, reg_b, immediate); break;
        default:
            std::cerr << "Unknown I-Type instruction: " << static_cast<int>(opcode) << "\n";
            break;
    }
}