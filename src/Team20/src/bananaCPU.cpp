#include "bananaCPU.h"
#include "bananaConsole.h"

#include <iostream>

#include <unordered_map>
#include <functional>

#define NUM_REGISTERS 32
#define PC_START_ADDR 0x8000
#define STACK_POINTER_START_ADDR 0x6100
#define SETUP_POINTER_ADDR 0x81E0
#define LOOP_POINTER_ADDR 0x81E4
#define RTYPE_OPCODE 38

enum iTypeOpcode {
    S8 = 0,
    JAL = 19,
    L16 = 36,
    BEQ = 37,
    ADDI = 51,
    L8U = 52,
    BNE = 58,
    J = 59,
    S16 = 61
};

enum rTypeFunc {
    XOR = 0,
    NOR = 3,
    JR = 19,
    SRL = 31,
    SLL = 36,
    ADD = 38,
    SUB = 41,
    SLT = 49,
    OR = 60,
    SRA = 62,
    AND = 63
};


BananaCPU::BananaCPU(BananaConsole *console) : console(console), pc(0x8000)
{
    // Initialize registers to zero
    for (int i = 0; i < NUM_REGISTERS; i++)
    {
        registers[i] = 0;
    }

    iTypeOpTable.insert(std::make_pair(iTypeOpcode::S8, &BananaCPU::S8));
    iTypeOpTable.insert(std::make_pair(iTypeOpcode::JAL, &BananaCPU::JAL));
    iTypeOpTable.insert(std::make_pair(iTypeOpcode::L16, &BananaCPU::L16));
    iTypeOpTable.insert(std::make_pair(iTypeOpcode::BEQ, &BananaCPU::BEQ));
    iTypeOpTable.insert(std::make_pair(iTypeOpcode::ADDI, &BananaCPU::ADDI));
    iTypeOpTable.insert(std::make_pair(iTypeOpcode::L8U, &BananaCPU::L8U));
    iTypeOpTable.insert(std::make_pair(iTypeOpcode::BNE, &BananaCPU::BNE));
    iTypeOpTable.insert(std::make_pair(iTypeOpcode::J, &BananaCPU::J));
    iTypeOpTable.insert(std::make_pair(iTypeOpcode::S16, &BananaCPU::S16));

    rTypeOpTable.insert(std::make_pair(rTypeFunc::XOR, &BananaCPU::XOR));  // Exclusive Or
    rTypeOpTable.insert(std::make_pair(rTypeFunc::NOR, &BananaCPU::NOR));  // Nor
    rTypeOpTable.insert(std::make_pair(rTypeFunc::JR, &BananaCPU::JR));  // Jump Register
    rTypeOpTable.insert(std::make_pair(rTypeFunc::SRL, &BananaCPU::SRL)); // Shift Right Logical
    rTypeOpTable.insert(std::make_pair(rTypeFunc::SLL, &BananaCPU::SLL)); // Shift Left Logical
    rTypeOpTable.insert(std::make_pair(rTypeFunc::ADD, &BananaCPU::ADD)); // Add
    rTypeOpTable.insert(std::make_pair(rTypeFunc::SUB, &BananaCPU::SUB)); // Subtract
    rTypeOpTable.insert(std::make_pair(rTypeFunc::SLT, &BananaCPU::SLT)); // Set Less Than
    rTypeOpTable.insert(std::make_pair(rTypeFunc::OR, &BananaCPU::OR));  // Or
    rTypeOpTable.insert(std::make_pair(rTypeFunc::SRA, &BananaCPU::SRA)); // Shift Right Arithmetic
    rTypeOpTable.insert(std::make_pair(rTypeFunc::AND, &BananaCPU::AND)); // And
}

void BananaCPU::reset()
{
    // console->useLogger().log(LogLevel::INFO, "Info with logger");
    // console->useLogger().log(LogLevel::WARNING, "Warning with logger");
    // console->useLogger().log(LogLevel::ERROR, "Error with logger");

    pc = PC_START_ADDR; // Reset program counter to start address

    // console->useLogger().log(LogLevel::WARNING, "TEsting", "more than one");


    console->useMemory().copyDataToRAM();
    for (int i = 0; i < NUM_REGISTERS; i++)
    {
        registers[i] = 0;
    }
    registers[29] = STACK_POINTER_START_ADDR;
    setup();
    while (true) {
        loop();
    }
}

void BananaCPU::setup()
{
    uint32_t setup_address = console->useMemory().l32(SETUP_POINTER_ADDR);

    // Step 2: Set PC to 0xFFFC before calling setup
    pc = 0xFFFC;

    // Step 3: Use JAL to jump to setup()
    JAL(0, 0, setup_address / 4); // Execute JAL instruction

    // Step 4: Execute setup instructions until JR $ra returns to 0x0000
    while (pc != 0x0000)
    {
        step();
    }
}

void BananaCPU::loop()
{
    // Step 1: Load loop address from memory at 0x81E4
    uint32_t loop_address = console->useMemory().l32(LOOP_POINTER_ADDR);

    // Step 2: Set PC to 0xFFFC before calling loop
    pc = 0xFFFC;

    // Step 3: Use JAL to jump to loop()
    JAL(0, 0, loop_address / 4); // Execute JAL to loop()


    // Step 4: Continuously execute instructions inside loop
    while (pc != 0x0000)
    {
        step();
    }

    // check if register 29 has reset to initial value

}

void BananaCPU::step()
{
    uint32_t instruction = console->useMemory().l32(pc);
    // std::cout << "instr: " << std::hex << "0x" <<  instruction << std::endl;
    uint32_t old_pc = pc;

    executeInstruction(instruction);

    // Only increment PC if it wasn't changed by a branch or jump
    if (pc >= 0x8000 && pc == old_pc)
    {
        pc += 4; // Move to next instruction
    }
    // std::cout << "new pc: " << std::hex << "0x" <<  pc << "\n" << std::endl;


}


void BananaCPU::executeInstruction(uint32_t instruction)
{
    if (pc < PC_START_ADDR)
    {
        std::cerr << "PC GOT OUT OF RANGE (LESS THAN 0x8000)" << std::endl;
    }
    uint32_t opcode = (instruction >> 26) & 0x3F;

    if (opcode == RTYPE_OPCODE)
    {
        // Execute R-type
        // std::cout << "Rtype" << std::endl;
        execRType(instruction);
    }
    else
    {
        // Execute I-type
        // std::cout << "Itype" << std::endl;
        execIType(instruction);
    }
}

// RTYPE

void BananaCPU::execRType(uint32_t instruction)
{
    uint32_t opcode = (instruction >> 26) & 0x3F; // Bits 31-26
    uint32_t reg_a = (instruction >> 21) & 0x1F;  // Bits 25-21
    uint32_t reg_b = (instruction >> 16) & 0x1F;  // Bits 20-16
    uint32_t reg_c = (instruction >> 11) & 0x1F;  // Bits 15-11
    uint32_t shift = (instruction >> 6) & 0x1F;   // Bits 10-6
    uint32_t function = instruction & 0x3F;

    // std::cout << "Opcode: " << std::dec << static_cast<int>(opcode) << "\n";
    // std::cout << "Reg A: " << std::dec << static_cast<int>(reg_a) << "\n";
    // std::cout << "Reg B: " << std::dec << static_cast<int>(reg_b) << "\n";
    // std::cout << "Reg C: " << std::dec << static_cast<int>(reg_c) << "\n";
    // std::cout << "Shift: " << std::dec << static_cast<int>(shift) << "\n";
    // std::cout << "Function: " << std::dec << static_cast<int>(function) << "\n";

    auto it = rTypeOpTable.find(function);
    if (it != rTypeOpTable.end())
    {
        // Call the corresponding function
        (this->*(it->second))(reg_a, reg_b, reg_c, shift);
    }
    else
    {
        std::cerr << "Unknown R-type function: " << function << std::endl;
    }
}

void BananaCPU::execIType(uint32_t instruction)
{
    uint32_t opcode = (instruction >> 26) & 0x3F; // Bits 31-26
    uint32_t reg_a = (instruction >> 21) & 0x1F;  // Bits 25-21
    uint32_t reg_b = (instruction >> 16) & 0x1F;  // Bits 20-16
    uint32_t immediate = instruction & 0xFFFF;    // Bits 15-0

    // std::cout << "Opcode: " << std::dec << static_cast<int>(opcode) << "\n";
    // std::cout << "Reg A: " << std::dec << static_cast<int>(reg_a) << "\n";
    // std::cout << "Reg B: " << std::dec << static_cast<int>(reg_b) << "\n";
    // std::cout << "Imm: " << std::dec << static_cast<int>(immediate) << "\n";

    // Lookup opcode in the instruction table
    auto it = iTypeOpTable.find(opcode);
    if (it != iTypeOpTable.end())
    {
        // Call the corresponding function
        (this->*(it->second))(reg_a, reg_b, immediate);
    }
    else
    {
        std::cerr << "Unknown I-type opcode: " << opcode << std::endl;
    }
}

// I-type instructions

void BananaCPU::S8(uint32_t reg_a, uint32_t reg_b, uint32_t immediate)
{

    uint32_t address = registers[reg_a] + immediate;
    uint8_t value = registers[reg_b] & 0xFF; // Store lower 8 bits
    // std::cout << "[S8] Storing " << std::hex << "0x" <<  (int)value << " at memory address " << std::hex << "0x" <<  address << std::endl;

    console->useMemory().write8(address, value);
}
void BananaCPU::JAL(uint32_t reg_a, uint32_t reg_b, uint32_t immediate)
{
    registers[31] = pc + 4;
    pc = immediate * 4;
    // std::cout << "[JAL] Jumping to " << std::hex << "0x" <<  pc << ", return address set to " << std::hex << "0x" <<  registers[31] << std::endl;
}
void BananaCPU::L16(uint32_t reg_a, uint32_t reg_b, uint32_t immediate)
{
    uint32_t address = registers[reg_a] + immediate;
    registers[reg_b] = console->useMemory().l16(address);
    // std::cout << "[L16] Loaded value " << std::hex << "0x" << registers[reg_b] << " from memory address " << std::hex << "0x" <<  address << " into R" << reg_b << std::endl;
}
void BananaCPU::BEQ(uint32_t reg_a, uint32_t reg_b, uint32_t immediate)
{
    // std::cout << "[BEQ] Checking if R" << reg_a << " (" << registers[reg_a] << ") == R" << reg_b << " (" << registers[reg_b] << ")" << std::endl;
    if (registers[reg_a] == registers[reg_b])
    {
        pc += 4 + (4 * immediate);
        // std::cout << "[BEQ] Branch taken, jumping to " << std::hex << "0x" <<  pc << std::endl;
    }
    else
    {
        // std::cout << "[BEQ] Branch not taken" << std::endl;
    }
}
void BananaCPU::ADDI(uint32_t reg_a, uint32_t reg_b, uint32_t immediate)
{
    registers[reg_b] = registers[reg_a] + static_cast<uint16_t>(immediate);
    // std::cout << "[ADDI] R" << reg_b << " = R" << reg_a << " (" << registers[reg_a] << ") + " << static_cast<int16_t>(immediate) << " -> " << registers[reg_b] << std::endl;
}
void BananaCPU::L8U(uint32_t reg_a, uint32_t reg_b, uint32_t immediate)
{
    uint32_t address = registers[reg_a] + immediate;
    registers[reg_b] = console->useMemory().l8u(address) & 0xFF; //
    // std::cout << "[L8U] Loaded value " << std::hex << "0x" <<  registers[reg_b] << " from memory address " << std::hex << "0x" <<  address << " into R" << reg_b << std::endl;
}
void BananaCPU::BNE(uint32_t reg_a, uint32_t reg_b, uint32_t immediate)
{
    // std::cout << "[BNE] Checking if R" << reg_a << " (" << registers[reg_a] << ") != R" << reg_b << " (" << registers[reg_b] << ")" << std::endl;
    if (registers[reg_a] != registers[reg_b])
    {
        pc += 4 + (4 * immediate);
        // std::cout << "[BNE] Branch taken, jumping to " << std::hex << "0x" <<  pc << std::endl;
    }
    else
    {
        // std::cout << "[BNE] Branch not taken" << std::endl;
    }
}
void BananaCPU::J(uint32_t reg_a, uint32_t reg_b, uint32_t immediate)
{
    pc = 4 * immediate;
    // std::cout << "[J] Jumping to " << std::hex << "0x" <<  pc << std::endl;
}

// 0b 100110 11111 00000 00000 00000 010011
void BananaCPU::S16(uint32_t reg_a, uint32_t reg_b, uint32_t immediate)
{
    uint32_t address = registers[reg_a] + immediate;
    console->useMemory().write16(address, registers[reg_b]);
    // std::cout << "[S16] Storing " << std::hex << "0x" << registers[reg_b] << " at memory address " << std::hex << "0x" <<  address << std::endl;
    // std::cout << "[DEBUG] Memory[" << address << "] updated to: " << console->useMemory().l16(address) << std::endl;

}

// R-type instructions

// 2.2.1 XOR: R[reg_c] = R[reg_a] ^ R[reg_b]
void BananaCPU::XOR(uint32_t reg_a, uint32_t reg_b, uint32_t reg_c, uint32_t shift)
{
    registers[reg_c] = registers[reg_a] ^ registers[reg_b];
    // std::cout << "[XOR] R" << reg_c << " = R" << reg_a << " (" << registers[reg_a] << ") ^ R" << reg_b << " (" << registers[reg_b] << ") -> " << registers[reg_c] << std::endl;
}

// 2.2.2 NOR: R[reg_c] = ~(R[reg_a] | R[reg_b])
void BananaCPU::NOR(uint32_t reg_a, uint32_t reg_b, uint32_t reg_c, uint32_t shift)
{
    registers[reg_c] = ~(registers[reg_a] | registers[reg_b]);
    // std::cout << "[NOR] R" << reg_c << " = ~(R" << reg_a << " | R" << reg_b << ") -> " << registers[reg_c] << std::endl;
}

// 2.2.3 JR: PC = R[reg_a]
void BananaCPU::JR(uint32_t reg_a, uint32_t reg_b, uint32_t reg_c, uint32_t shift)
{
    // std::cout << "[JR] Jumping to address in R" << std::dec << reg_a << " -> " << std::hex << "0x" <<  registers[reg_a] << std::endl;
    pc = registers[reg_a];
}

// 2.2.4 SRL: R[reg_c] = (unsigned) R[reg_b] >> shift_value
void BananaCPU::SRL(uint32_t reg_a, uint32_t reg_b, uint32_t reg_c, uint32_t shift)
{
    registers[reg_c] = static_cast<uint32_t>(registers[reg_b]) >> shift;
    // std::cout << "[SRL] R" << reg_c << " = R" << reg_b << " >> " << shift << " -> " << registers[reg_c] << std::endl;
}

// 2.2.5 SLL: R[reg_c] = R[reg_b] << shift_value
void BananaCPU::SLL(uint32_t reg_a, uint32_t reg_b, uint32_t reg_c, uint32_t shift)
{
    registers[reg_c] = registers[reg_b] << shift;
    // std::cout << "[SLL] R" << reg_c << " = R" << reg_b << " << " << shift << " -> " << registers[reg_c] << std::endl;
}

// 2.2.6 ADD: R[reg_c] = R[reg_a] + R[reg_b]
void BananaCPU::ADD(uint32_t reg_a, uint32_t reg_b, uint32_t reg_c, uint32_t shift)
{
    registers[reg_c] = registers[reg_a] + registers[reg_b];
    // std::cout << "[ADD] R" << reg_c << " = R" << reg_a << " + R" << reg_b << " -> " << registers[reg_c] << std::endl;
}

// 2.2.7 SUB: R[reg_c] = R[reg_a] - R[reg_b]
void BananaCPU::SUB(uint32_t reg_a, uint32_t reg_b, uint32_t reg_c, uint32_t shift)
{
    registers[reg_c] = registers[reg_a] - registers[reg_b];
    // std::cout << "[SUB] R" << reg_c << " = R" << reg_a << " - R" << reg_b << " -> " << registers[reg_c] << std::endl;
}

// 2.2.8 SLT: R[reg_c] = (R[reg_a] < R[reg_b])
void BananaCPU::SLT(uint32_t reg_a, uint32_t reg_b, uint32_t reg_c, uint32_t shift)
{
    registers[reg_c] = (registers[reg_a] < registers[reg_b]) ? 1 : 0;
    // std::cout << "[SLT] R" << reg_c << " = (R" << reg_a << " < R" << reg_b << ") ? 1 : 0 -> " << registers[reg_c] << std::endl;
}

// 2.2.9 OR: R[reg_c] = R[reg_a] | R[reg_b]
void BananaCPU::OR(uint32_t reg_a, uint32_t reg_b, uint32_t reg_c, uint32_t shift)
{
    uint32_t result = registers[reg_a] | registers[reg_b];
    // std::cout << "[OR] R" << reg_c << " = R" << reg_a << " (" << std::hex << "0x" <<  registers[reg_a]
            //   << ") | R" << reg_b << " (" << std::hex << "0x" <<  registers[reg_b]
            //   << ") -> " << std::hex << "0x" <<  result << std::endl;
    registers[reg_c] = result;
}

// 2.2.10 SRA: R[reg_c] = (signed) R[reg_b] >> shift_value
void BananaCPU::SRA(uint32_t reg_a, uint32_t reg_b, uint32_t reg_c, uint32_t shift)
{
    int32_t signed_value = static_cast<int32_t>(registers[reg_b]);
    int32_t result = signed_value >> shift;
    // std::cout << "[SRA] R" << reg_c << " = R" << reg_b << " (" << std::hex << "0x" <<  signed_value
            //   << ") >> " << shift << " -> " << std::hex << "0x" <<  result << std::endl;
    registers[reg_c] = result;
}

// 2.2.11 AND: R[reg_c] = R[reg_a] & R[reg_b]
void BananaCPU::AND(uint32_t reg_a, uint32_t reg_b, uint32_t reg_c, uint32_t shift)
{
    uint32_t result = registers[reg_a] & registers[reg_b];
    // std::cout << "[AND] R" << reg_c << " = R" << reg_a << " (" << std::hex << "0x" <<  registers[reg_a]
    //           << ") & R" << reg_b << " (" << std::hex << "0x" <<  registers[reg_b]
    //           << ") -> " << std::hex << "0x" <<  result << std::endl;
    registers[reg_c] = result;
}
