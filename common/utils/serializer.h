#ifndef SERIALIZER_H
#define SERIALIZER_H

#include <cstdint>
#include <string>
#include <vector>

class Serializer {
public:
    static void serialize_uint16(uint16_t value, char* dst);
    static uint16_t deserialize_uint16(const char* src);

    static std::vector<char> deserialize_variable_char(const char* src, size_t len);
};

#endif
