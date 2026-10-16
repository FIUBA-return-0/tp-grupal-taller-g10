#include "client_handler.h"

#include "constants.h"
#include "receiver.h"
#include "sender.h"
/* to do: create printer */
#include <iostream>

void ClientHandler::run() {
    sender = new Sender(protocol, sender_queue);
    receiver = new Receiver(protocol, receiver_queue);
    while (should_keep_running()) {
        void* request = receiver_queue.pop();
        void* response = game_monitor.process_command(request);
        sender_queue.try_push(response);
    }
}

void ClientHandler::hard_kill() {
    stop();
    sender->stop();
    receiver->stop();
    try {
        protocol.close_connecion();
    } catch (const LibError&) {
        std::cerr << CLOSED_CONNECTION;
    }
    sender->join();
    receiver->join();
}
