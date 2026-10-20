#include "protocol.h"

#include <stdexcept>
#include <utility>

#include <netinet/in.h>

Protocol::Protocol(Socket&& socket): skt(std::move(socket)) {}


uint8_t Protocol::receive_uint8() {
    uint8_t value = 0;
    const int received = skt.recvall(&value, sizeof(value));

    if (received == 0) {
        throw std::runtime_error("Error al recibir 1 byte, socket cerrado.");
    }

    return value;
}


uint16_t Protocol::receive_uint16() {
    uint16_t value = 0;
    const int received = skt.recvall(&value, sizeof(value));

    if (received == 0) {
        throw std::runtime_error("Error al recibir 2 bytes, socket cerrado.");
    }

    return ntohs(value);
}


std::string Protocol::receive_string(uint16_t len) {
    std::string text(len, '\0');
    const int received = skt.recvall(text.data(), len);

    if (received != len) {
        throw std::runtime_error("Error al recibir un string, socket cerrado.");
    }

    return text;
}


Opcode Protocol::receive_opcode() { return static_cast<Opcode>(receive_uint8()); }


void Protocol::send_uint8(uint8_t value) {
    const int sent = skt.sendall(&value, sizeof(value));

    if (sent == 0) {
        throw std::runtime_error("Error al enviar 1 byte, socket cerrado.");
    }
}


void Protocol::send_uint16(uint16_t value) {
    const uint16_t net = htons(value);
    const int sent = skt.sendall(&net, sizeof(net));

    if (sent == 0) {
        throw std::runtime_error("Error al enviar 2 bytes, socket cerrado.");
    }
}


void Protocol::send_string(const std::string& text) {
    if (text.empty()) {
        return;
    }

    const int sent = skt.sendall(text.data(), text.size());

    if (sent == 0) {
        throw std::runtime_error("Error al enviar un string, socket cerrado.");
    }
}


void Protocol::send_opcode(Opcode opcode) { send_uint8(static_cast<uint8_t>(opcode)); }
