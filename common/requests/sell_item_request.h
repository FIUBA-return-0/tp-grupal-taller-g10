#ifndef SELL_ITEM_REQUEST
#define SELL_ITEM_REQUEST

#include <memory>
#include <string>
#include <vector>

#include "../../server/entities/npc_utils/npc_attributes.h"
#include "../../server/visitors/request_visitor.h"
#include "../parseable.h"
#include "common/protocol.h"

#include "request.h"

class SellItemRequest: public IParseable, public IRequest {
public:
    std::string username;
    NPCType npc;
    ItemType item;
    uint8_t amount;

    SellItemRequest(const std::string& username, const NPCType& npc, const ItemType& item,
                    const uint8_t amount);

    void accept(RequestVisitor& visitor) const override;

    static std::shared_ptr<SellItemRequest> fromProtocol(Protocol& protocol);

    std::vector<char> parse() override;
};

#endif
