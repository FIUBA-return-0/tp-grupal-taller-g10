#include "serializer.h"

#include <cstring>

#include <arpa/inet.h>

void Serializer::serialize_uint16(uint16_t value, char* dst) {
    const uint16_t network_value = htons(value);
    memcpy(dst, &network_value, sizeof(uint16_t));
}

uint16_t Serializer::deserialize_uint16(const char* src) {
    uint16_t aux;
    memcpy(&aux, src, sizeof(uint16_t));
    return ntohs(aux);
}

void Serializer::serialize_variable(const std::vector<uint16_t>& values, const char* dst) {
    std::vector<char> aux(values.size());
    size_t offset = 0;
    for (const auto& v: values) {
        serialize_uint16(v, aux.data() + offset);
        offset += 2;
    }
    memcpy(aux.data(), dst, sizeof(values) * 2);
}
void Serializer::serialize_variable(const std::vector<uint8_t>& values, const char* dst) {
    std::vector<char> aux(values.size());
    memcpy(aux.data(), dst, sizeof(values));
}
std::vector<uint16_t> Serializer::deserialize_variable(const char* src, size_t len) {
    std::vector<uint16_t> res(len);
    for (size_t i = 0; i < len; i += 2) {
        res.push_back(deserialize_uint16(&src[i]));
    }
    return res;
}
std::vector<char> Serializer::deserialize_variable_char(const char* src, size_t len) {
    std::vector<char> res(src, src + len);
    return res;
}
