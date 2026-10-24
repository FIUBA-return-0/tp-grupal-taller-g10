#ifndef BUFFER_CONSTRUCTOR_H
#define BUFFER_CONSTRUCTOR_H

#include <cstdint>
#include <string>
#include <vector>

class BufferConstructor {
public:
    explicit BufferConstructor(size_t sz = 0);

    void write_byte(int8_t value);
    void write_uint16(int16_t value);
    void write_string(const std::string& value);

    std::vector<char> get_buffer();

private:
    std::vector<char> buffer;
};
#endif
