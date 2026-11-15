#include "serializer.h"

#include <cstring>

#include <arpa/inet.h>

void Serializer::serializeInt16(int16_t value, char* dst) {
    const int16_t network_value = htons(value);
    std::memcpy(dst, &network_value, sizeof(int16_t));
}

int16_t Serializer::deserializeInt16(const char* src) {
    int16_t network_value;
    std::memcpy(&network_value, src, sizeof(uint16_t));
    return ntohs(network_value);
}

void Serializer::serializeUInt32(uint32_t value, char* dst) {
    const uint32_t network_value = htonl(value);
    std::memcpy(dst, &network_value, sizeof(uint32_t));
}

uint32_t Serializer::deserializeUInt32(const char* src) {
    uint32_t network_value;
    std::memcpy(&network_value, src, sizeof(uint32_t));
    return ntohl(network_value);
}
