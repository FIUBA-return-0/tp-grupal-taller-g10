#ifndef SELL_ITEM_REQUEST
#define SELL_ITEM_REQUEST

#include <cstdint>
#include <memory>
#include <string>
#include <vector>

#include "../../server/visitors/request_visitor.h"
#include "../parseable.h"
#include "common/item_type.h"
#include "common/npc_type.h"
#include "common/protocol.h"

#include "request.h"

class SellItemRequest: public IParseable, public IRequest {
public:
    std::string username;
    NPCType npc;
    uint8_t slot;
    ItemType item{};
    uint8_t amount;

    SellItemRequest(const std::string& username, const NPCType& npc, uint8_t slot,
                    const ItemType& item, uint8_t amount);

    void accept(RequestVisitor& visitor) const override;

    static std::shared_ptr<SellItemRequest> fromProtocol(Protocol& protocol);

    std::vector<char> parse() override;
};

#endif
