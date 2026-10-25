#ifndef PROTOCOL_H
#define PROTOCOL_H
#include <memory>
#include <string>

#include "libs/socket.h"

#include "parseable.h"

class Protocol {
private:
    Socket skt;

public:
    explicit Protocol(Socket skt);

    void send(IParseable& msg);
    std::shared_ptr<IParseable> recv();

    char read_byte();
    int16_t recv_int16();
    std::string recv_string();
};

#endif
