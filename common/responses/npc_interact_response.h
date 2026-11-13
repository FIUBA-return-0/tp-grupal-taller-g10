#ifndef NPC_INTERACT_RESPONSE_H
#define NPC_INTERACT_RESPONSE_H

#include <memory>
#include <set>
#include <string>
#include <vector>

#include "../../server/entities/npc_utils/npc_attributes.h"
#include "../parseable.h"
#include "../protocol.h"
#include "client/network/response_visitor.h"

#include "response.h"

class NPCInteractResponse: public IParseable, public IResponse {
public:
    std::set<std::string> commands;
    NPCType npc;

    NPCInteractResponse(const NPCType& npc, const std::set<std::string>& commands);

    static std::shared_ptr<NPCInteractResponse> fromProtocol(Protocol& proto);

    std::vector<char> parse() override;
    void accept(ResponseVisitor& visitor) const override;
};

#endif
