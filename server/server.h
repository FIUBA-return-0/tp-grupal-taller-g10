#ifndef SERVER_H
#define SERVER_H

#include "acceptor_protocol.h"
#include "game_monitor.h"
#include "server_reader.h"

class Server {
private:
    GameMonitor monitor;
    AcceptorProtocol protocol;
    ServerReader reader;

public:
    Server(const Server& other) = delete;
    Server& operator=(const Server& other) = delete;

    explicit Server(AcceptorProtocol&& protocol);

    int run_server();
};

#endif
