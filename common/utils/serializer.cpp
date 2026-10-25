#include "serializer.h"

#include <cstring>

#include <arpa/inet.h>

void Serializer::serialize_uint16(int16_t value, char* dst) {
    const int16_t network_value = htons(value);
    std::memcpy(dst, &network_value, sizeof(int16_t));
}

int16_t Serializer::deserialize_int16(const char* src) {
    int16_t network_value;
    std::memcpy(&network_value, src, sizeof(uint16_t));
    return ntohs(network_value);
}
