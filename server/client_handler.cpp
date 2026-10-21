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
        // auto req = protocol.recv_req();
        // uint8_t opcode = req->get_opcode();
        //
        // if (opcode != 1 && opcode != 2) {
        //     // despeus ver si cortamos o volvemos a pedir;
        //     throw std::runtime_error("mandaste cualquier ocsa pa");
        // }
        // // std::string username = req->get_username();
        // // QueuePair queues;
        // //
        // // //! esto hay que hacerle un double-dispatch.
        // // if (opcode == 1) {
        // //     queues = game_monitor.create_party(username);
        // // } else if (opcode == 2) {
        // //     queues = game_monitor.join_player(username);
        // // }
        //
        //
        // receiver = std::make_unique<Receiver<ClientRequest, ServerProtocol>>(protocol,
        // queues.first);
        //
        // sender = std::make_unique<Sender<ServerResponse, ServerProtocol>>(protocol,
        // queues.second);
        // sender.value()->start();
        // receiver.value()->start();
        // std::unique_lock<std::mutex> lck(mutex);
        // while (!woken) {
        //     cv.wait(lck);
        // }
        // woken = false;
        // restart_sender_receiver();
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
