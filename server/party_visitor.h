#ifndef PARTY_VISITOR_H
#define PARTY_VISITOR_H
#include <memory>

#include "lobby_visitor.h"
#include "party.h"
#include "request_visitor.h"

class Party;

class PartyVisitor: public RequestVisitor {
private:
    Party& party;

public:
    explicit PartyVisitor(Party& party);
    std::shared_ptr<RecvQueue> visit(const CreateRequest& request) override;
    std::shared_ptr<RecvQueue> visit(const JoinRequest& request) override;
    position_t visit(const MoveRequest& request) override;
};

#endif
