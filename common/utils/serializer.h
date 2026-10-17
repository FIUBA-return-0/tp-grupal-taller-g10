#ifndef SERIALIZER_H
#define SERIALIZER_H
#include <cstdint>
#include <vector>

class Serializer {
public:
    static void serialize_uint16(uint16_t value, char* dst);
    static uint16_t deserialize_uint16(const char* src);

    static void serialize_variable(const std::vector<uint16_t>& values, const char* dst);
    static void serialize_variable(const std::vector<uint8_t>& values, const char* dst);

    static std::vector<uint16_t> deserialize_variable(const char* src, size_t len);
    static std::vector<char> deserialize_variable_char(const char* src, size_t len);
};


#endif
