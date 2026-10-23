#ifndef BUFFER_CONSTRUCTOR_H
#define BUFFER_CONSTRUCTOR_H

#include <cstdint>
#include <string>
#include <vector>

class BufferConstructor {
public:
    explicit BufferConstructor(size_t sz = 0);

    void write_byte(int8_t value);
    void write_byte(uint8_t value);

    void write_int16(int16_t value);
    void write_uint16(uint16_t value);

    void write_string(const std::string& value);
    void write_bytes(const std::vector<char>& values);
    void write_bytes(const std::vector<uint8_t>& values);

    std::vector<char> get_buffer();

private:
    std::vector<char> buffer;
};
#endif
