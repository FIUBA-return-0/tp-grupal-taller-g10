#ifndef CLIENT_HANDLER_H
#define CLIENT_HANDLER_H
#include <memory>
#include <optional>

#include "../common/receiver.h"
#include "../common/sender.h"
#include "common/protocol.h"

#include "game_monitor.h"


class ClientHandler: public Thread {
private:
    Protocol protocol;
    GameMonitor& game_monitor;
    std::unique_ptr<Receiver<Request, Protocol>> receiver;
    std::unique_ptr<Sender<Response, Protocol>> sender;
    std::mutex mutex;
    std::condition_variable cv;
    bool woken;

    void restart_sender_receiver();


public:
    ClientHandler(Protocol&& peer_protocol, GameMonitor& monitor);

    void run() override;
    void hard_kill();

    ClientHandler(const ClientHandler&) = delete;
    ClientHandler& operator=(const ClientHandler&) = delete;

    ClientHandler(ClientHandler&& other) = delete;
    ClientHandler& operator=(ClientHandler&& other) = delete;
};

#endif
