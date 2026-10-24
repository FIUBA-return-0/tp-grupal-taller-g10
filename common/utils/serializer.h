#ifndef SERIALIZER_H
#define SERIALIZER_H

#include <cstdint>
#include <vector>

class Serializer {
public:
    static void serialize_uint16(uint16_t value, char* dst);
    static uint16_t deserialize_uint16(const char* src);
};

#endif
