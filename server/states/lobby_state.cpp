#include "lobby_state.h"

#include <memory>
#include <utility>

#include "party_state.h"

LobbyState::LobbyState(GameMonitor& monitor, std::shared_ptr<SenderQueue> sender_queue):
        game_monitor(monitor), sender_queue(sender_queue), visitor(monitor, this->sender_queue) {}
std::unique_ptr<State> LobbyState::handleRequest(std::shared_ptr<IRequest> req) {
    req->accept(visitor);
    auto membership = visitor.getPartyMembership();
    if (membership.recv_queue)
        return std::make_unique<PartyState>(std::move(membership), game_monitor, sender_queue,
                                            visitor.getUsername());
    return nullptr;
}
