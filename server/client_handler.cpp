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
        sender_queue(Queue<int>(67)) {}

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

        auto q_req = Queue<std::shared_ptr<IExecutable>>();
        auto q_res = Queue<int>();

        if (opcode == 1) {
            q_req, q_res = game_monitor.create_party();
        }

        if (opcode == 2) {
            q_req, q_res = game_monitor.join_player();
        }
        // cppcheck-suppress unusedScopedObject
        Receiver(q_req);
        // cppcheck-suppress unusedScopedObject
        Sender(q_res);
        sender->start();
        receiver->start();
        condition_variable.wait();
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
