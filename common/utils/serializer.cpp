#include "serializer.h"

#include <cstring>

#include <arpa/inet.h>

void Serializer::serialize_uint16(uint16_t value, char* dst) {
    const uint16_t network_value = htons(value);
    std::memcpy(dst, &network_value, sizeof(uint16_t));
}

uint16_t Serializer::deserialize_uint16(const char* src) {
    uint16_t network_value;
    std::memcpy(&network_value, src, sizeof(uint16_t));
    return ntohs(network_value);
}
