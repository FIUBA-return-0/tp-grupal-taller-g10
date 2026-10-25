#include "protocol.h"

#include <string>
#include <utility>
#include <vector>

#include "libs/liberror.h"
#include "utils/serializer.h"

Protocol::Protocol(Socket skt): skt(std::move(skt)) {}

void Protocol::send(IParseable& msg) {
    std::vector<char> parsed_msg = msg.parse();
    if (const int s = skt.sendall(parsed_msg.data(), parsed_msg.size()); s == 0) {
        throw std::runtime_error("Error: message not sent");
    }
}

char Protocol::read_byte() {
    char aux;
    if (const int s = skt.recvall(&aux, sizeof(char)); s == 0) {
        throw std::runtime_error("Error reading from socket");
    }
    return aux;
}
int16_t Protocol::recv_int16() {
    char aux[2];
    if (const int s = skt.recvall(&aux, sizeof(uint16_t)); s == 0) {
        throw std::runtime_error("Error reading from socket");
    }
    return Serializer::deserialize_int16(aux);
}

std::string Protocol::recv_string() {
    std::string res;
    try {
        uint16_t len;
        char net_len[2];
        skt.recvall(&net_len, sizeof(len));
        len = Serializer::deserialize_int16(net_len);

        if (len > 0) {
            res.resize(len);
            skt.recvall(res.data(), len);
        }
    } catch (const LibError& _) {
        throw std::runtime_error("Error reading message from socket");
    } catch (const std::exception& e) {
        throw std::runtime_error(e.what());
    }
    return res;
}
