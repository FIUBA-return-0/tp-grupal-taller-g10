#ifndef CLIENT_HANDLER_H
#define CLIENT_HANDLER_H
#include <memory>
#include <optional>

#include "../common/receiver.h"
#include "../common/sender.h"
#include "common/protocol.h"
#include "states/state.h"

#include "game_monitor.h"


class ClientHandler {
private:
    Protocol protocol;
    GameMonitor& game_monitor;
    std::shared_ptr<SenderQueue> sender_queue;  // server -> cliente
    std::unique_ptr<Receiver> receiver;
    std::unique_ptr<Sender> sender;

    std::unique_ptr<State> state;
    void close_sender_queue() const;

public:
    ClientHandler(Protocol&& peer_protocol, GameMonitor& monitor);
    void launch() const;
    [[nodiscard]] bool is_alive() const;
    void join() const;
    void hardKill();
    void handle(std::shared_ptr<IRequest> req);


    ClientHandler(const ClientHandler&) = delete;
    ClientHandler& operator=(const ClientHandler&) = delete;

    ClientHandler(ClientHandler&& other) = delete;
    ClientHandler& operator=(ClientHandler&& other) = delete;
};

#endif
