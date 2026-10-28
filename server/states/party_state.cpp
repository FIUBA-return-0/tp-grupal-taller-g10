#include "party_state.h"

#include <memory>
PartyState::PartyState(Party& party): visitor(PartyVisitor(party)) {}


void PartyState::handleRequest(std::shared_ptr<IRequest> req) { req->accept(visitor); }
