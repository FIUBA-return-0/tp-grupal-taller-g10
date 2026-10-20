#ifndef SERVER_PROTOCOL_H
#define SERVER_PROTOCOL_H

#include <memory>

#include "../common/command_dto.h"
#include "../common/protocol.h"

class ServerProtocol: public Protocol {
public:
    explicit ServerProtocol(Socket skt);

    std::shared_ptr<CommandDTO> recv_req();
    void send_res(uint8_t msg);
};

#endif
