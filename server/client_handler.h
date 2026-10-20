#ifndef CLIENT_HANDLER_H
#define CLIENT_HANDLER_H
#include <memory>
#include <optional>

#include "common/receiver.h"
#include "common/sender.h"

#include "game_monitor.h"
#include "server_protocol.h"


class ClientHandler: public Thread {
private:
    ServerProtocol protocol;
    GameMonitor& game_monitor;
    std::optional<std::unique_ptr<Receiver<ClientRequest, ServerProtocol>>> receiver;
    std::optional<std::unique_ptr<Sender<ServerResponse, ServerProtocol>>> sender;
    std::mutex mutex;
    std::condition_variable cv;
    bool woken;

    void restart_sender_receiver();


public:
    ClientHandler(ServerProtocol&& peer_protocol, GameMonitor& monitor);

    void run() override;
    void hard_kill();

    ClientHandler(const ClientHandler&) = delete;
    ClientHandler& operator=(const ClientHandler&) = delete;

    ClientHandler(ClientHandler&& other) = delete;
    ClientHandler& operator=(ClientHandler&& other) = delete;
};

#endif
