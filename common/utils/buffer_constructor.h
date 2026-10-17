#ifndef BUFFER_CONSTRUCTOR_H
#define BUFFER_CONSTRUCTOR_H
#include <cstdint>
#include <string>
#include <vector>

class BufferConstructor {
public:
    explicit BufferConstructor(size_t sz);

    void write_byte(uint8_t value);
    void write_uint16(uint16_t value);

    void write_variable_byte(const std::string& values);
    void write_variable_byte(const std::vector<uint16_t>& values);
    void write_variable_byte(const std::vector<uint8_t>& values);

    std::vector<char> get_buffer();

private:
    std::vector<char> buffer;
};


#endif
