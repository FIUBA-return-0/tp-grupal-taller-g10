#ifndef PROTOCOL_H
#define PROTOCOL_H

#include <cstdint>
#include <string>
#include <utility>

#include "../common/libs/socket.h"

enum class Opcode : uint8_t { CREATE, JOIN, MOVE };

class Protocol {

public:
    Protocol(const Protocol& other) = delete;
    Protocol& operator=(const Protocol& other) = delete;

    Protocol(Protocol&& other) = default;
    Protocol& operator=(Protocol&& other) = default;

    virtual ~Protocol() = default;

    explicit Protocol(Socket&& socket);

protected:
    Socket skt;

    uint8_t receive_uint8();

    uint16_t receive_uint16();

    std::string receive_string(uint16_t len);

    Opcode receive_opcode();

    void send_uint8(uint8_t value);

    void send_uint16(uint16_t value);

    void send_string(const std::string& string);

    void send_opcode(Opcode opcode);
};

#endif
