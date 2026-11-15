#include "protocol.h"

#include <stdexcept>
#include <string>
#include <utility>
#include <vector>

#include "libs/liberror.h"
#include "utils/request_parser.h"
#include "utils/serializer.h"


Protocol::Protocol(Socket skt, Parser parser): skt(std::move(skt)), parser(std::move(parser)) {}


void Protocol::send(IParseable& msg) {
    std::vector<char> parsed_msg = msg.parse();
    if (const int s = skt.sendall(parsed_msg.data(), parsed_msg.size()); s == 0) {
        throw std::runtime_error("Error: message not sent");
    }
}
std::shared_ptr<IParseable> Protocol::recv() {
    const uint8_t opcode = readByte();

    return parser(opcode, *this);
}
void Protocol::shutdown() { skt.shutdown(2); }


char Protocol::readByte() {
    char aux;
    if (const int s = skt.recvall(&aux, sizeof(char)); s == 0) {
        throw std::runtime_error("Error reading from socket");
    }
    return aux;
}
int16_t Protocol::readInt16() {
    char aux[2];
    if (const int s = skt.recvall(&aux, sizeof(uint16_t)); s == 0) {
        throw std::runtime_error("Error reading from socket");
    }
    return Serializer::deserializeInt16(aux);
}

uint32_t Protocol::readUInt32() {
    char aux[4];
    if (const int s = skt.recvall(&aux, sizeof(uint32_t)); s == 0) {
        throw std::runtime_error("Error reading from socket");
    }
    return Serializer::deserializeUInt32(aux);
}

void Protocol::writeUInt32(uint32_t value) {
    char aux[4];
    Serializer::serializeUInt32(value, aux);
    if (const int s = skt.sendall(aux, sizeof(uint32_t)); s == 0) {
        throw std::runtime_error("Error: message not sent");
    }
}

// Se encarga de leer el largo y el string que le sigue
std::string Protocol::readString() {
    const auto len = static_cast<uint16_t>(readInt16());

    std::string res(len, '\0');
    if (len > 0 && skt.recvall(res.data(), len) == 0) {
        throw std::runtime_error("Error reading from socket");
    }
    return res;
}
