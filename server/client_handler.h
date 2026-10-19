#ifndef CLIENT_HANDLER_H
#define CLIENT_HANDLER_H
#include <memory>
#include <optional>

#include "common/executable.h"
#include "common/protocol.h"

#include "game_monitor.h"
#include "receiver.h"
#include "sender.h"


class ClientHandler: public Thread {
private:
    Protocol protocol;
    GameMonitor& game_monitor;
    std::optional<std::unique_ptr<Receiver>> receiver;
    std::optional<std::unique_ptr<Sender>> sender;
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
