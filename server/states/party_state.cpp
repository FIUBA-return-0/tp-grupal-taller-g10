#include "party_state.h"

#include <memory>
#include <utility>

#include "common/requests/quit_party_request.h"

#include "lobby_state.h"

PartyState::PartyState(std::shared_ptr<RecvQueue> party_queue, GameMonitor& game_monitor,
                       std::shared_ptr<SenderQueue> sender_queue):
        party_queue(std::move(party_queue)),
        game_monitor(game_monitor),
        sender_queue(std::move(sender_queue)) {}


std::unique_ptr<State> PartyState::handleRequest(std::shared_ptr<IRequest> req) {
    if (auto msg = std::dynamic_pointer_cast<IParseable>(req))
        party_queue->push(msg);
    if (std::dynamic_pointer_cast<QuitPartyRequest>(req)) {
        return std::make_unique<LobbyState>(game_monitor, sender_queue);
    }
    return nullptr;
}
