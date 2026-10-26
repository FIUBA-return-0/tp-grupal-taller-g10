#include "party_visitor.h"

#include <memory>

#include "common/requests/create_request.h"
#include "common/requests/move_request.h"

#include "party.h"

PartyVisitor::PartyVisitor(Party& party): party(party) {}

std::shared_ptr<RecvQueue> PartyVisitor::visit(const CreateRequest& request) {
    throw std::runtime_error("cannto fullfill request for " + request.getPartyName());
}

std::shared_ptr<RecvQueue> PartyVisitor::visit(const JoinRequest& request) {
    throw std::runtime_error("cannto fullfill request for " + request.getPartyName());
}

position_t PartyVisitor::visit(const MoveRequest& request) { return party.move(request); }
