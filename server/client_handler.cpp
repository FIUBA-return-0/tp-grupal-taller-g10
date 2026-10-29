#include "client_handler.h"

#include <memory>
#include <utility>


ClientHandler::ClientHandler(Protocol&& peer_protocol, GameMonitor& monitor):
        protocol(std::move(peer_protocol)),
        game_monitor(monitor),
        sender_queue(std::make_shared<SenderQueue>()),
        receiver(std::make_unique<Receiver>(
                protocol, std::make_shared<Queue<std::shared_ptr<IParseable>>>(), this)),
        sender(std::make_unique<Sender>(protocol,
                                        std::make_shared<Queue<std::shared_ptr<IParseable>>>())) {}


void ClientHandler::launch() const {
    receiver->start();
    sender->start();
}
void ClientHandler::hardKill() {
    receiver->stop();
    sender->stop();
    sender_queue->close();
    try {
        protocol.shutdown();
    } catch (const std::exception& e) {
        // ya estaba cerrado no importa
    }
}

void ClientHandler::handle(std::shared_ptr<IRequest> req) {
    try {
        if (auto next_state = state->handleRequest(std::move(req))) {
            state = std::move(next_state);
        }
    } catch (const std::exception& e) {}
}
