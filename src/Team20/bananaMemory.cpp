#include "bananaMemory.h"
#include "bananaConsole.h"
#include "string.h"

#include <fstream>
#include <iostream>

BananaMemory::BananaMemory(BananaConsole *console, const std::string &filename)
{
    memset(mem_array, 0, 0x7000); // set ram to all zeros
    // Open the file
    std::ifstream file(filename, std::ios::binary | std::ios::ate);

    // Check if file is opened successfully
    if (!file.is_open())
    {
        std::cerr << "Error opening file: " << filename << std::endl;
        exit(1);
    }

    // Get the size of the file
    size_t file_size = file.tellg();
    if (file_size != 0x8000)
    {
        std::cerr << "bad file size" << std::endl;
        exit(1);
    }

    // Reset file pointer to the beginning
    file.seekg(0, std::ios::beg);

    file.read(reinterpret_cast<char *>(mem_array + 0x8000), 0x8000);

    // Close the file
    file.close();

    // console->useLogger().log(LogLevel::INFO, "")
    // std::cout << "Need to open " << filename << std::endl;
}

void BananaMemory::copyDataToRAM()
{
    memset(mem_array, 0, 0x7000); 
    uint32_t rom_data_addr = l32(0x81e8); // Load Data Address (ROM)
    uint32_t ram_data_addr = l32(0x81ec); // Program Data Address (RAM)
    uint32_t data_size = l32(0x81f0);     // Data Size

    // std::cout << "load rom data addr at: " << std::hex << rom_data_addr << std::endl;
    // std::cout << "program ram data addr at: " << std::hex << ram_data_addr << std::endl;
    // std::cout << "data size: " << std::hex << data_size << std::endl;


    // Use memcpy for fast memory copying
    memcpy(&mem_array[ram_data_addr], &mem_array[rom_data_addr], data_size);

    // std::cout << "[DEBUG] FIRST 32 BYTES Memory[] updated to: " << l32(ram_data_addr) << std::endl;

}


uint8_t BananaMemory::l8u(uint16_t load_address) const
{
    uint8_t out = 0;
    if (load_address == 0x7000)
    {
        // get controller data
    }
    else if (load_address == 0x7100)
    {
        out = getchar();
    }
    else
    {
        out = mem_array[load_address];
    }
    return out;
}

uint16_t BananaMemory::l16(uint16_t load_address) const
{
    if (load_address & 1)
    {
        std::cerr << "warning: trying to read word not on an aligned word addr" << std::endl;
    }
    return (l8u(load_address) << 8) | l8u(load_address + 1); // method to combine two addresses using SHIFT and OR
}

uint32_t BananaMemory::l32(uint16_t load_address) const
{
    uint32_t out = 0;
    if (load_address & 0b11)
    {
        std::cerr << "warning: trying to read word not on an aligned word addr" << std::endl;
    }
    out |= (l8u(load_address) << 24);
    out |= (l8u(load_address + 1) << 16);
    out |= (l8u(load_address + 2) << 8);
    out |= (l8u(load_address + 3));

    return out;
}

void BananaMemory::write8(uint16_t address, uint8_t value)
{
    if (address == 0x7110)
    {
        // std::cout << "stdout accessed" << std::endl;
        // stdout
        std::cout << value;
    }
    else if (address == 0x7120)
    {
        // stderr
        std::cerr << value;
    }
    else if (address == 0x7200)
    {
        // STOP
        exit(1);
    }
    else
    {
        mem_array[address] = value;
    }
}

void BananaMemory::write16(uint16_t address, uint16_t value)
{
    if (address & 1)
    {
        std::cerr << "warning: trying to write word not on an aligned word addr" << std::endl;
    }
    write8(address, value >> 8);
    write8(address + 1, value & 0xFF);
}

void BananaMemory::write32(uint16_t address, uint32_t value)
{
    if (address & 0b11)
    {
        std::cerr << "warning: trying to write dword not on an aligned word addr" << std::endl;
    }
    write8(address, (value >> 24) & 0xFF);
    write8(address + 1, (value >> 16) & 0xFF);
    write8(address + 2, (value >> 8) & 0xFF);
    write8(address + 3, value & 0xFF);
}