#ifndef PROTOCOL_H
#define PROTOCOL_H
#include <memory>
#include <vector>

#include "libs/socket.h"

#include "executable.h"

class Protocol {
private:
    Socket skt;

public:
    explicit Protocol(Socket skt);
    void send_req(IParseable& msg);
    void send_res(int msg);
    std::shared_ptr<IExecutable> recv_req();
    uint8_t recv_res();
    uint8_t read_byte();
    uint16_t read_uint16();
    std::vector<char> read_variable_len(size_t len);
    // int recv_res();
};

#endif
