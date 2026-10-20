#ifndef SERVER_PROTOCOL_H
#define SERVER_PROTOCOL_H
#include "common/protocol.h"
#include "common/requestDTO.h"
#include "common/responseDTO.h"

class ServerProtocol: public Protocol {
public:
    explicit ServerProtocol(Socket skt);

    void send_res(const ServerResponse& res);
    void send_move(const MoveResponse& res);
    void send_create(const CreateResponse& res);
    void send_join(const JoinResponse& res);
    ClientRequest recv_req();
};

#endif
