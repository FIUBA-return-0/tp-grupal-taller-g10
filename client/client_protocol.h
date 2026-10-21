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

    void send_request(const Request& request);

    Response receive_response();

private:
    void send_create_game(const CreateRequest& request);
    void send_join_game(const JoinRequest& request);
    void send_move(const MoveRequest& request);

    Response receive_create_game();
    Response receive_join_game();
    Response receive_move();
};

#endif
