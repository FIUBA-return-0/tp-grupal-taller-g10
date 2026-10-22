#ifndef SERVER_PROTOCOL_H
#define SERVER_PROTOCOL_H
#include <stdexcept>

#include "common/protocol.h"
#include "common/requestDTO.h"
#include "common/responseDTO.h"

class ServerProtocol: public Protocol {
private:
    void send_move(const MoveResponse& res);
    void send_create(const CreateResponse& res);
    void send_join(const JoinResponse& res);

    Request recv_move();
    Request recv_join();
    Request recv_req();

public:
    explicit ServerProtocol(Socket skt);

    void send_res(const Response& res);
    Request recv_create();
};

#endif
