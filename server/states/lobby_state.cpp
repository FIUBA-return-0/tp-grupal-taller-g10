#include "lobby_state.h"

#include <memory>
#include <utility>

#include "party_state.h"

LobbyState::LobbyState(GameMonitor& game_monitor): visitor(LobbyVisitor(game_monitor)) {}

std::unique_ptr<State> LobbyState::handleRequest(std::shared_ptr<IRequest> req) {
    req->accept(visitor);

    if (auto party_queue = visitor.getParty())
        return std::make_unique<PartyState>(std::move(party_queue));
    return nullptr;
}
