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
        protocol(std::move(peer_protocol)), game_monitor(monitor), woken(false) {}

/*
* clientHandler::start(){
    Command = proto.recv()
    if (comando == join || comando == create){
        Queue  q_req,q_res =partyMonitor.create()
        Receiver(q_req)
        recv->start()
        Sender(q_res)
        sender->start()
        wait()
    }

 */

void ClientHandler::run() {
    while (should_keep_running()) {
        auto req = protocol.recv_req();
        uint8_t opcode = req->get_opcode();

        if (opcode != 1 && opcode != 2) {
            // despeus ver si cortamos o volvemos a pedir;
            throw std::runtime_error("mandaste cualquier ocsa pa");
        }

        QueuePair queues;

        if (opcode == 1) {
            queues = game_monitor.create_party();
        } else if (opcode == 2) {
            queues = game_monitor.join_player();
        }

        // cppcheck-suppress unusedScopedObject
        Receiver(protocol, queues.first);
        // cppcheck-suppress unusedScopedObject
        Sender(protocol, queues.second);
        sender.value()->start();
        receiver.value()->start();
        std::unique_lock<std::mutex> lck(mutex);
        while (!woken) {
            cv.wait(lck);
        }
        woken = false;
        sender.value()->stop();
        receiver.value()->stop();
        receiver.value()->join();
        sender.value()->join();
        receiver.reset();
        sender.reset();
    }
}

void ClientHandler::hard_kill() {
    stop();
    sender.value()->stop();
    receiver.value()->stop();
    // try {
    //     protocol.close_connection();
    // } catch (const LibError&) {
    //     std::cerr << CLOSED_CONNECTION;
    // }
    sender.value()->join();
    receiver.value()->join();
}
