#ifndef MEMORYBUFFER_H
#define MEMORYBUFFER_H

#include <iostream>
#include <fstream>
#include <vector>
#include <cstdint>

class MemoryBuffer {
private:
    std::vector<uint8_t> buffer;
    size_t bufferSize;

public:
    explicit MemoryBuffer(size_t size = 65536);
    bool readFile(const std::string& filePath);
    void clearBuffer();
    std::vector<uint8_t> getBytes(size_t start = 0, size_t length = 0) const;
    void writeBytes(size_t start, const std::vector<uint8_t>& data); // NEW FUNCTION
    size_t getBufferSize() const;

    uint32_t readWord(size_t address) const ;

};

#endif // MEMORYBUFFER_H
