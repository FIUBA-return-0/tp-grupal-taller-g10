#ifndef PROTOCOL_H
#define PROTOCOL_H
#include <memory>
#include <vector>

#include "libs/socket.h"

class Protocol {
protected:
    Socket skt;

public:
    explicit Protocol(Socket skt);
    virtual ~Protocol() = default;

    uint8_t read_byte();
    uint16_t read_uint16();
    std::vector<char> read_variable_len(size_t len);

    void send_byte(uint8_t byte);
    void send_bytes(const std::vector<char>& bytes);

    Socket& get_socket();

    Protocol(const Protocol&) = delete;
    Protocol& operator=(const Protocol&) = delete;

    Protocol(Protocol&& other) = default;
    Protocol& operator=(Protocol&& other) = default;
};

#endif
