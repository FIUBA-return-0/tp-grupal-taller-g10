#ifndef SERIALIZER_H
#define SERIALIZER_H

#include <cstdint>
#include <vector>

class Serializer {
public:
    static void serializeInt16(int16_t value, char* dst);
    static int16_t deserializeInt16(const char* src);
};

#endif
