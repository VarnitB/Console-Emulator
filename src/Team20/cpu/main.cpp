#include "MemoryBuffer.h"
#include "cpu.h"

int main() {

    // TESTING FETCH INSTRUCTION FROM MEMORY

    // MemoryBuffer memory; // Create a memory buffer
    // CPU cpu(&memory);    // Pass memory buffer to CPU

    // std::string filePath = "hello_world1.slug"; // Replace with actual file path
    // if (memory.readFile(filePath)) {
    //     cpu.fetchInstruction(0); // Fetch first instruction
    // }

    // return 0;

    // TESTING READ AND WRITE WORD AND BYTE
    // MemoryBuffer memory(65536); // 64 KB Memory
    // CPU cpu(&memory);

    // std::string filePath = "hello_world1.slug"; // Change to your file
    // if (memory.readFile(filePath)) {
    //     std::cout << "Testing Memory Read/Write...\n";

    //     // Write operations
    //     cpu.writeByte(100, 0x42); // Write a single byte (0x42) at address 100
    //     cpu.writeWord(200, 0x12345678); // Write 4-byte word at address 200

    //     // Read operations
    //     uint8_t byteValue = cpu.readByte(100);
    //     uint32_t wordValue = cpu.readWord(200);

    //     std::cout << "Byte Read from Address 100: 0x" << std::hex << (int)byteValue << "\n";
    //     std::cout << "Word Read from Address 200: 0x" << std::hex << wordValue << "\n";
    // }

    // return 0;



    // TESTING INSTRUCTIONS: g++ -o program main.cpp MemoryBuffer.cpp CPU.cpp && ./program
    MemoryBuffer memory(65536);
    CPU cpu(&memory);

    std::string filePath = "hello_world2.slug";
    if (memory.readFile(filePath)) {
        cpu.setup();

        std::cout << std::hex << memory.readWord(0x81f0) << std::endl;

        for (int i = 0; i < 30; i++) {
            
            cpu.executeInstruction();
        }
    }

    return 0;
}


