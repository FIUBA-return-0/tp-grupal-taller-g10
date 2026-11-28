#include "party_state.h"

#include <memory>
#include <utility>

#include "common/requests/gift_answer_request.h"
#include "common/requests/leave_bed_request.h"
#include "common/requests/quit_party_request.h"
#include "common/requests/sleep_request.h"

#include "lobby_state.h"

PartyState::PartyState(PartyMembership membership, GameMonitor& game_monitor,
                       std::shared_ptr<SenderQueue> sender_queue, std::string username):
        membership(std::move(membership)),
        game_monitor(game_monitor),
        sender_queue(std::move(sender_queue)),
        username(std::move(username)) {}

bool PartyState::isStillInParty() const {
    const auto current_party = membership.party.lock();
    return current_party && current_party->hasConnection(username, sender_queue);
}

std::unique_ptr<State> PartyState::handleRequest(std::shared_ptr<IRequest> req) {
    if (!isStillInParty()) {
        return std::make_unique<LobbyState>(game_monitor, sender_queue);
    }
    if (auto sleep = std::dynamic_pointer_cast<SleepRequest>(req);
        sleep && sleep->username != username)
        return nullptr;
    if (auto leave = std::dynamic_pointer_cast<LeaveBedRequest>(req);
        leave && leave->username != username)
        return nullptr;
    // solo el propio receptor puede aceptar o rechazar su regalo
    if (auto answer = std::dynamic_pointer_cast<GiftAnswerRequest>(req);
        answer && answer->username != username)
        return nullptr;

    if (auto msg = std::dynamic_pointer_cast<IParseable>(req))
        membership.recv_queue->push(msg);
    if (std::dynamic_pointer_cast<QuitPartyRequest>(req)) {
        return std::make_unique<LobbyState>(game_monitor, sender_queue);
    }
    return nullptr;
}
