#ifndef ACCEPTOR_PROTOCOL_H
#define ACCEPTOR_PROTOCOL_H

#include "../common/libs/socket.h"

#include "server_protocol.h"

class AcceptorProtocol {
private:
    Socket acceptor;

public:
    AcceptorProtocol(const AcceptorProtocol& other) = delete;
    AcceptorProtocol& operator=(const AcceptorProtocol& other) = delete;

    AcceptorProtocol(AcceptorProtocol&& other) = default;
    AcceptorProtocol& operator=(AcceptorProtocol&& other) = default;

    explicit AcceptorProtocol(Socket&& socket);

    ServerProtocol accept_client();

    void stop_accepting();
};

#endif
