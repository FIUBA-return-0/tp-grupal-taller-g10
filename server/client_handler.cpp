#include "client_handler.h"

#include <algorithm>
#include <memory>
#include <utility>

#include "states/lobby_state.h"


ClientHandler::ClientHandler(Protocol&& peer_protocol, GameMonitor& monitor):
        protocol(std::move(peer_protocol)),
        // game_monitor(monitor),
        sender_queue(std::make_shared<SenderQueue>()),
        receiver(std::make_unique<Receiver>(protocol,
                                            std::make_shared<Queue<std::shared_ptr<IParseable>>>(),
                                            [this](std::shared_ptr<IParseable> msg) {
                                                auto req = std::dynamic_pointer_cast<IRequest>(msg);
                                                if (req) {
                                                    handle(std::move(req));
                                                }
                                            })),
        sender(std::make_unique<Sender>(protocol, sender_queue)),
        state(std::make_unique<LobbyState>(monitor, sender_queue)) {}


void ClientHandler::launch() const {
    receiver->start();
    sender->start();
}

void ClientHandler::hardKill() {
    receiver->stop();
    sender->stop();
    close_sender_queue();
    try {
        protocol.shutdown();
    } catch (const std::exception&) {
        // ya estaba cerrado, no importa
    }
}

void ClientHandler::handle(std::shared_ptr<IRequest> req) {
    try {
        if (auto next_state = state->handleRequest(std::move(req))) {
            state = std::move(next_state);
        }
    } catch (const std::exception& e) {}
}

bool ClientHandler::is_alive() const { return receiver->is_alive(); }

void ClientHandler::join() {
    receiver->join();
    close_sender_queue();
    sender->join();
}

void ClientHandler::close_sender_queue() {
    try {
        sender_queue->close();
    } catch (const std::runtime_error&) {
        // ya estaba cerrada
    }
}
