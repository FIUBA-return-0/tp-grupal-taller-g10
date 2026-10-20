#include "protocol.h"

#include <memory>
#include <stdexcept>
#include <utility>
#include <vector>

#include "utils/serializer.h"

Protocol::Protocol(Socket skt): skt(std::move(skt)) {}

uint8_t Protocol::read_byte() {
    char aux;
    if (const int s = skt.recvall(&aux, sizeof(uint8_t)); s == 0) {
        throw std::runtime_error("Error al recibir byte");
    }
    return static_cast<uint8_t>(aux);
}

uint16_t Protocol::read_uint16() {
    char aux[2];
    if (const int s = skt.recvall(aux, sizeof(uint16_t)); s == 0) {
        throw std::runtime_error("Error al recibir uint16");
    }
    return Serializer::deserialize_uint16(aux);
}

std::vector<char> Protocol::read_variable_len(size_t len) {
    std::vector<char> res(len);
    for (size_t i = 0; i < len; ++i) {
        res[i] = read_byte();
    }
    return res;
}

void Protocol::send_byte(uint8_t byte) {
    if (const int s = skt.sendall(&byte, sizeof(uint8_t)); s == 0) {
        throw std::runtime_error("Error al enviar byte");
    }
}

void Protocol::send_bytes(const std::vector<char>& bytes) {
    if (const int s = skt.sendall(bytes.data(), bytes.size()); s == 0) {
        throw std::runtime_error("Error al enviar bytes");
    }
}

Socket& Protocol::get_socket() { return skt; }
