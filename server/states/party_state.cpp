#include "party_state.h"

#include <memory>
#include <utility>

PartyState::PartyState(std::shared_ptr<RecvQueue> party_queue):
        party_queue(std::move(party_queue)) {}


std::unique_ptr<State> PartyState::handleRequest(std::shared_ptr<IRequest> req) {
    if (auto msg = std::dynamic_pointer_cast<IParseable>(req))
        party_queue->push(msg);
    return nullptr;
}
