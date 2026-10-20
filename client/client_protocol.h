#ifndef CLIENT_PROTOCOL_H
#define CLIENT_PROTOCOL_H

#include "../common/protocol.h"
#include "../common/requestDTO.h"
#include "../common/responseDTO.h"

class ClientProtocol: Protocol {

public:
    ClientProtocol(const ClientProtocol& other) = delete;
    ClientProtocol& operator=(const ClientProtocol& other) = delete;

    ClientProtocol(ClientProtocol&& other) = default;
    ClientProtocol& operator=(ClientProtocol&& other) = default;

    explicit ClientProtocol(Socket&& socket);

    void send_request(const ClientRequest& request);

    ServerResponse receive_response();

private:
    void send_create_game(const CreateCmd& request);
    void send_join_game(const JoinCmd& request);
    void send_move(const MoveCmd& request);

    ServerResponse receive_create_game();
    ServerResponse receive_join_game();
    ServerResponse receive_move();
};

#endif
