#ifndef CLIENT_PROTOCOL_H
#define CLIENT_PROTOCOL_H

#include "../common/command_dto.h"
#include "../common/protocol.h"

class ClientProtocol: public Protocol {
public:
    explicit ClientProtocol(Socket skt);

    void send_req(const CommandDTO& msg);
    uint8_t recv_res();
};

#endif
