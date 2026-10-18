#include "client_handler.h"

#include "constants.h"
#include "receiver.h"
#include "sender.h"
/* to do: create printer */
#include <iostream>
#include <memory>
#include <utility>

#include "common/libs/liberror.h"

ClientHandler::ClientHandler(Protocol&& peer_protocol, GameMonitor& monitor):
        protocol(std::move(peer_protocol)),
        game_monitor(monitor),
        receiver_queue(Queue<std::shared_ptr<IExecutable>>(67)),
        sender_queue(Queue<int>(67)),
        receiver(new Receiver(protocol, receiver_queue)),
        sender(new Sender(protocol, sender_queue)) {}

void ClientHandler::run() {
    sender->start();
    receiver->start();
    while (should_keep_running()) {
        const auto req = receiver_queue.pop();
        // auto response = req->execute(game_monitor);
        sender_queue.try_push(game_monitor.placeholder(1));
    }
}

void ClientHandler::hard_kill() {
    stop();
    sender->stop();
    receiver->stop();
    // try {
    //     protocol.close_connection();
    // } catch (const LibError&) {
    //     std::cerr << CLOSED_CONNECTION;
    // }
    sender->join();
    receiver->join();
}
