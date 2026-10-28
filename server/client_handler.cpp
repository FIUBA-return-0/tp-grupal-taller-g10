#include "client_handler.h"

#include <memory>
#include <utility>


ClientHandler::ClientHandler(Protocol&& peer_protocol, GameMonitor& monitor):
        game_monitor(monitor),
        receiver(std::make_unique<Receiver>(
                peer_protocol, std::make_shared<Queue<std::shared_ptr<IParseable>>>(), this)),
        sender(std::make_unique<Sender>(peer_protocol,
                                        std::make_shared<Queue<std::shared_ptr<IParseable>>>())) {}


void ClientHandler::launch() const {
    receiver->start();
    sender->start();
}

void ClientHandler::handle(std::shared_ptr<IRequest> req) {
    std::unique_ptr<State> next_state = state->handleRequest(std::move(req));

    if (next_state != nullptr) {
        state = std::move(next_state);
    }
}
