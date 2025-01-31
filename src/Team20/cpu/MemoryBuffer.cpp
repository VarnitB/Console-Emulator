#include "MemoryBuffer.h"

MemoryBuffer::MemoryBuffer(size_t size) : bufferSize(size) {}

// bool MemoryBuffer::readFile(const std::string& filePath) {
//     std::ifstream file(filePath, std::ios::binary);
//     if (!file) {
//         std::cerr << "Error: Cannot open file '" << filePath << "'\n";
//         return false;
//     }

//     buffer.clear();
//     std::vector<uint8_t> tempBuffer(bufferSize);

//     while (file.read(reinterpret_cast<char*>(tempBuffer.data()), bufferSize) || file.gcount()) {
//         buffer.insert(buffer.end(), tempBuffer.begin(), tempBuffer.begin() + file.gcount());
//     }

//     file.close();
//     std::cout << "File '" << filePath << "' read into memory. Size: " << buffer.size() << " bytes.\n";
//     return true;
// }

// EDITS Memory buffer so that the slug file starts at 0x8000
bool MemoryBuffer::readFile(const std::string& filePath) {
    std::ifstream file(filePath, std::ios::binary);
    if (!file) {
        std::cerr << "Error: Cannot open file '" << filePath << "'\n";
        return false;
    }

    // Ensure buffer is at least 64KB and initialized to zero
    buffer.resize(0x10000, 0);

    // Load the file starting at address 0x8000
    file.seekg(0, std::ios::end);
    size_t fileSize = file.tellg();
    file.seekg(0, std::ios::beg);

    if (fileSize > (0x10000 - 0x8000)) {
        std::cerr << "Error: File is too large to fit in memory!\n";
        return false;
    }

    file.read(reinterpret_cast<char*>(&buffer[0x8000]), fileSize);
    file.close();

    std::cout << "File '" << filePath << "' read into memory. Size: " << fileSize << " bytes.\n";
    return true;
}


void MemoryBuffer::clearBuffer() {
    buffer.clear();
    std::cout << "Memory buffer cleared.\n";
}

std::vector<uint8_t> MemoryBuffer::getBytes(size_t start, size_t length) const {
    if (start >= buffer.size()) {
        std::cerr << "Error: Start position out of range.\n";
        return std::vector<uint8_t>();
    }
    if (length == 0 || start + length > buffer.size()) {
        length = buffer.size() - start;
    }
    return std::vector<uint8_t>(buffer.begin() + start, buffer.begin() + start + length);
}

void MemoryBuffer::writeBytes(size_t start, const std::vector<uint8_t>& data) {
    if (start + data.size() > buffer.size()) {
        std::cerr << "Error: Write exceeds memory buffer size.\n";
        return;
    }
    std::copy(data.begin(), data.end(), buffer.begin() + start);
}

uint32_t MemoryBuffer::readWord(size_t address) const {
    if (address + 3 >= buffer.size()) {
        std::cerr << "Error: Attempted to read out-of-bounds word at 0x" << std::hex << address << "\n";
        return 0;
    }
    return (buffer[address] << 24) | (buffer[address + 1] << 16) |
           (buffer[address + 2] << 8) | buffer[address + 3];
}



size_t MemoryBuffer::getBufferSize() const {
    return buffer.size();
}
