#ifndef PARTY_STATE_H
#define PARTY_STATE_H
#include <memory>

#include "server/party_visitor.h"

#include "state.h"

class PartyState: public State {
    PartyVisitor visitor;

    explicit PartyState(Party& party);
    void handleRequest(std::shared_ptr<IRequest> req) override;
    ~PartyState() override = default;
};

#endif
