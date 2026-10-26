#include "request_visitor.h"

#include "common/requests/create_request.h"
#include "common/requests/join_request.h"

RequestVisitor::RequestVisitor(GameMonitor& game_monitor, Party& party):
        game_monitor(game_monitor), party(party) {}

// que tiene que hacer el clientHandler cuando se quiere crear una partida?
void RequestVisitor::visit(const CreateRequest& request) {
    game_monitor.create_party(request.getUsername(), request.getPartyName());
}


void RequestVisitor::visit(const JoinRequest& request) {
    game_monitor.create_party(request.getUsername(), request.getPartyName());
}


void RequestVisitor::visit(const MoveRequest& request) { party.move(request); }
