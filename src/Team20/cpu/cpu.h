#include "BananaMem.h"

// Add memory as a parameter to CPU
class CPU {
private:
    uint16_t programCounter; // Program Counter
    BananaMem* memory; // Pointer to the memory object

public:
    CPU(BananaMem* mem);

    // Program Counter management
    uint16_t getProgramCounter() const;
    void setProgramCounter(uint16_t value);


    // Add methods to interface with BananaMem
    uint8_t fetchInstructionByte(uint16_t address);
    void executeInstruction();
};
