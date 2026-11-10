#ifndef NPC_INTERACT_REQUEST
#define NPC_INTERACT_REQUEST

#include <memory>
#include <string>
#include <vector>

#include "../../server/entities/npc_utils/npc_attributes.h"
#include "../../server/visitors/request_visitor.h"
#include "../parseable.h"
#include "common/protocol.h"

#include "request.h"

class GetCatalogRequest: public IParseable, public IRequest {
public:
    std::string username;
    NPCType npc;

    GetCatalogRequest(const std::string& username, const NPCType& npc);

    void accept(RequestVisitor& visitor) const override;

    static std::shared_ptr<GetCatalogRequest> fromProtocol(Protocol& protocol);

    std::vector<char> parse() override;
};

#endif
