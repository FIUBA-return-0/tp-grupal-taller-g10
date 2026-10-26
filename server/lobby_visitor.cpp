#include "lobby_visitor.h"

#include <mem>

#include "common/queues_types.h"
#include "common/requests/create_request.h"
#include "common/requests/join_request.h"
#include "common/requests/move_request.h"

#include "game_monitor.h" ory>

LobbyVisitor::LobbyVisitor(GameMonitor& game_monitor): game_monitor(game_monitor) {}

std::shared_ptr<RecvQueue> LobbyVisitor::visit(const CreateRequest& request) {
    auto sender_queue = std::make_shared<SenderQueue>();
    return game_monitor.create_party(request.getUsername(), request.getPartyName(), sender_queue);
}

std::shared_ptr<RecvQueue> LobbyVisitor::visit(const JoinRequest& request) {
    auto sender_queue = std::make_shared<SenderQueue>();
    return game_monitor.join_player(request.getUsername(), request.getPartyName(), sender_queue);
}

position_t LobbyVisitor::visit(const MoveRequest& request) {
    // puse el username solo porque sino no uso el request
    throw std::runtime_error("cannot fullfill request for " + request.getUsername());
}
