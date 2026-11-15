#ifndef BUFFER_CONSTRUCTOR_H
#define BUFFER_CONSTRUCTOR_H

#include <cstdint>
#include <string>
#include <vector>

class BufferConstructor {
public:
    explicit BufferConstructor(size_t sz = 0);

    void writeByte(int8_t value);
    void writeInt16(int16_t value);
    void writeUInt32(uint32_t value);
    void writeString(const std::string& value);
    void writeVector(const std::vector<char>& value);

    std::vector<char> getBuffer();

private:
    std::vector<char> buffer;
};
#endif
