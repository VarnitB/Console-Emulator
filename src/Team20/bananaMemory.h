#pragma once

#include <memory>
#include <string>

#define MEM_ARRAY_SIZE 0x10000

class BananaConsole;

class BananaMemory {
private:
    BananaConsole *console;
    // std::unique_ptr<char[]> contents_;
    uint8_t mem_array[MEM_ARRAY_SIZE];
 
public:
    BananaMemory(BananaConsole *console, const std::string &filename);
    uint8_t l8u(uint16_t load_address) const;
    uint16_t l16(uint16_t load_address) const;
    uint32_t l32(uint16_t load_address) const;
    uint16_t address_to_setup() const {
        return l16(0x81e0+2);
    }
    
    void write8(uint16_t address, uint8_t value);
    void write16(uint16_t address, uint16_t value);
    void write32(uint16_t address, uint32_t value);

    void copyDataToRAM();

};