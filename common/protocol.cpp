#include "protocol.h"

#include <memory>
#include <stdexcept>
#include <utility>
#include <vector>

#include "commands/move_command.h"
#include "utils/serializer.h"

#include "executable.h"
Protocol::Protocol(Socket skt): skt(std::move(skt)) {}

void Protocol::send_req(IParseable& msg) {
    const auto aux = msg.parse();
    if (const int s = skt.sendall(msg.parse().data(), aux.size()); s == 0) {
        throw std::runtime_error("Error: Message not sent");
    }
}
void Protocol::send_res(const int msg) {
    const char aux = static_cast<char>(msg);
    if (const int s = skt.sendall(&aux, sizeof(char)); s == 0) {
        throw std::runtime_error("Error: Message not sent");
    }
}

std::shared_ptr<IExecutable> Protocol::recv_req() {
    uint8_t opcode;
    if (const int s = skt.recvall(&opcode, sizeof(uint8_t)); s == 0) {
        throw std::runtime_error("Error:Message not sent");
    }
    return IExecutable::create(*this, opcode);
}

uint8_t Protocol::recv_res() { return read_byte(); }

uint8_t Protocol::read_byte() {
    char aux;
    if (const int s = skt.recvall(&aux, sizeof(uint8_t)); s == 0) {
        throw std::runtime_error("mal ahi");
    }
    return static_cast<uint8_t>(aux);
}

uint16_t Protocol::read_uint16() {
    char aux;
    if (const int s = skt.recvall(&aux, sizeof(uint16_t)); s == 0) {
        throw std::runtime_error("mal ahi");
    }
    return Serializer::deserialize_uint16(&aux);
}

std::vector<char> Protocol::read_variable_len(size_t len) {
    std::vector<char> res(len);
    for (size_t i = 0; i < len; ++i) {
        res[i] = read_byte();
    }
    return res;
}
