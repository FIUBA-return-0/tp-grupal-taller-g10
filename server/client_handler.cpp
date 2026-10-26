#include "client_handler.h"

#include <memory>
#include <utility>


ClientHandler::ClientHandler(Protocol&& peer_protocol, GameMonitor& monitor):
        protocol(std::move(peer_protocol)), game_monitor(monitor) {}


void ClientHandler::run() {  //! no hilo
    game_monitor.placeholder();
    // while (should_keep_running()) {
    //     auto req = protocol.recv();
    //
    //     if (auto join_req = std::get_if<JoinRequest>(&req)) {
    //         queues = game_monitor.join_player(join_req->username, join_req->party_name);
    //     }
    //     if (auto create_req = std::get_if<CreateRequest>(&req)) {
    //         queues = game_monitor.create_party(create_req->username, create_req->party_name);
    //     }
    //
    //
    //     receiver = std::make_unique<Receiver<Request, ServerProtocol>>(protocol, queues.first);
    //     sender = std::make_unique<Sender<Response, ServerProtocol>>(protocol, queues.second);
    //     sender->start();
    //     receiver->start();
    //     std::unique_lock<std::mutex> lck(mutex);
    //     while (!woken) {
    //         cv.wait(lck);
    //     }
    //     woken = false;
    //     restart_sender_receiver();
    // }
}

void ClientHandler::hard_kill() {
    stop();
    restart_sender_receiver();
    // try {
    //     protocol.close_connection();
    // } catch (const LibError&) {
    //     std::cerr << CLOSED_CONNECTION;
    // }
}

void ClientHandler::restart_sender_receiver() {
    sender->stop();
    receiver->stop();
    receiver->join();
    sender->join();
    receiver.reset();
    sender.reset();
}
