#ifndef BUY_ITEM_REQUEST
#define BUY_ITEM_REQUEST

#include <memory>
#include <string>
#include <vector>

#include "../../server/entities/npc_utils/npc_attributes.h"
#include "../../server/visitors/request_visitor.h"
#include "../parseable.h"
#include "common/protocol.h"

#include "request.h"

class BuyItemRequest: public IParseable, public IRequest {
public:
    std::string username;
    NPCType npc;
    ItemType item;
    uint8_t amount;
    uint16_t user_balance;

    BuyItemRequest(const std::string& username, const NPCType& npc, const ItemType& item,
                   const uint8_t amount, const uint16_t user_balance);

    void accept(RequestVisitor& visitor) const override;

    static std::shared_ptr<BuyItemRequest> fromProtocol(Protocol& protocol);

    std::vector<char> parse() override;
};

#endif
