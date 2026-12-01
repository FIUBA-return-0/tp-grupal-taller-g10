#ifndef ACCEPTOR_H
#define ACCEPTOR_H

#include <algorithm>
#include <memory>
#include <vector>

#include "../common/libs/thread.h"

#include "acceptor_protocol.h"
#include "client_handler.h"
#include "game_monitor.h"

class Acceptor: public Thread {

private:
    AcceptorProtocol protocol;
    GameMonitor& monitor;
    std::vector<std::unique_ptr<ClientHandler>> clients;

    void clear();

    void reap();

    void stop() override;

public:
    Acceptor(const Acceptor&) = delete;
    Acceptor& operator=(const Acceptor&) = delete;

    Acceptor(AcceptorProtocol&& protocol, GameMonitor& monitor);

    void run() override;

    ~Acceptor() override;
};

#endif
