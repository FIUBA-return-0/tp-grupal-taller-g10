#ifndef NPC_INTERACT_REQUEST_H
#define NPC_INTERACT_REQUEST_H

#include <memory>
#include <string>
#include <vector>

#include "../../server/request_visitor.h"
#include "../parseable.h"
#include "common/protocol.h"

#include "request.h"

class NPCInteractRequest: public IParseable, public IRequest {
public:
    std::string username;
    std::string npc;

    NPCInteractRequest(const std::string& username, const std::string& npc);

    void accept(RequestVisitor& visitor) const override;

    static std::shared_ptr<NPCInteractRequest> fromProtocol(Protocol& protocol);

    std::vector<char> parse() override;
};

#endif
