#include <iostream>
#include <cstdint>
#include <array>

const uint16_t STACK_START = 0x6100;
const uint16_t STACK_END = 0x4100;

// Simulated Banana CPU Registers
std::array<uint16_t, 32> registers = {0}; // 32 registers
uint16_t programCounter = 0x8000;         // Starting PC value

// Stack memory simulation
std::array<uint16_t, (STACK_START - STACK_END) / 2> stack = {0};
uint16_t stackPointer = STACK_START; // Start stack at the defined location

// Push a word onto the stack
void push(uint16_t value) {
    if (stackPointer - 2 < STACK_END) {
        std::cerr << "Stack overflow!" << std::endl;
        return;
    }
    stackPointer -= 2; // Move stack pointer down
    stack[(stackPointer - STACK_END) / 2] = value;
    std::cout << "Pushed: 0x" << std::hex << value << " SP: 0x" << stackPointer << std::endl;
}

// Pop a word from the stack
uint16_t pop() {
    if (stackPointer >= STACK_START) {
        std::cerr << "Stack underflow!" << std::endl;
        return 0;
    }
    uint16_t value = stack[(stackPointer - STACK_END) / 2];
    stackPointer += 2; // Move stack pointer up
    std::cout << "Popped: 0x" << std::hex << value << " SP: 0x" << stackPointer << std::endl;
    return value;
}

// Simulate a JAL instruction (Jump and Link)
void jumpAndLink(uint16_t address) {
    registers[31] = programCounter + 4; // Store the return address
    programCounter = address;
    std::cout << "Jumped to: 0x" << std::hex << address << ", Link Register: 0x" << registers[31] << std::endl;
}

int main() {
    // Initialize stack pointer
    registers[29] = STACK_START;

    // Example stack operations
    push(0x1234);
    push(0x5678);
    uint16_t poppedValue = pop();

    // Example JAL operation
    jumpAndLink(0x8100);

    // Program Counter behavior
    programCounter += 4; // Simulate sequential execution
    std::cout << "Next instruction address: 0x" << std::hex << programCounter << std::endl;

    return 0;
}





// load 