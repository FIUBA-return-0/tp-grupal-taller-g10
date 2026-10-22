#include "client_handler.h"

#include <string>

#include "common/receiver.h"
#include "common/sender.h"

#include "constants.h"
/* to do: create printer */
#include <iostream>
#include <memory>
#include <utility>

#include "common/libs/liberror.h"

ClientHandler::ClientHandler(ServerProtocol&& peer_protocol, GameMonitor& monitor):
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
        game_monitor.placeholder(woken);
        auto req = protocol.recv_req();

        if (!std::holds_alternative<JoinRequest>(req) &&
            !std::holds_alternative<CreateRequest>(req)) {
            throw std::invalid_argument("Invalid command");
        }

        QueuePair queues;

        if (auto join_req = std::get_if<JoinRequest>(&req)) {
            queues = game_monitor.create_party(join_req->username, join_req->party_name);
        }
        if (auto create_req = std::get_if<CreateRequest>(&req)) {
            queues = game_monitor.create_party(create_req->username, create_req->party_name);
        }


        receiver = std::make_unique<Receiver<Request, ServerProtocol>>(protocol, queues.first);

        sender = std::make_unique<Sender<Response, ServerProtocol>>(protocol, queues.second);
        sender.value()->start();
        receiver.value()->start();
        std::unique_lock<std::mutex> lck(mutex);
        while (!woken) {
            cv.wait(lck);
        }
        woken = false;
        restart_sender_receiver();
    }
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
    sender.value()->stop();
    receiver.value()->stop();
    receiver.value()->join();
    sender.value()->join();
    receiver.reset();
    sender.reset();
}
