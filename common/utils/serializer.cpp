#include "serializer.h"

#include <cstring>

#include <arpa/inet.h>

void Serializer::serialize_int16(int16_t value, char* dst) {
    const uint16_t network_value = htons(static_cast<uint16_t>(value));
    std::memcpy(dst, &network_value, sizeof(int16_t));
}

int16_t Serializer::deserialize_int16(const char* src) {
    uint16_t network_value;
    std::memcpy(&network_value, src, sizeof(uint16_t));
    return static_cast<int16_t>(ntohs(network_value));
}

void Serializer::serialize_uint16(uint16_t value, char* dst) {
    const uint16_t network_value = htons(value);
    std::memcpy(dst, &network_value, sizeof(uint16_t));
}

uint16_t Serializer::deserialize_uint16(const char* src) {
    uint16_t network_value;
    std::memcpy(&network_value, src, sizeof(uint16_t));
    return ntohs(network_value);
}

std::vector<char> Serializer::deserialize_variable_char(const char* src, size_t len) {
    return std::vector<char>(src, src + len);
}
