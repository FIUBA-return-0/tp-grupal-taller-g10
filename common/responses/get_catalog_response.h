#ifndef GET_CATALOG_RESPONSE_H
#define GET_CATALOG_RESPONSE_H

#include <memory>
#include <unordered_map>
#include <vector>

#include "../parseable.h"
#include "../types_temp.h"
#include "client/network/response_visitor.h"
#include "common/npc_type.h"
#include "common/protocol.h"

#include "response.h"

class GetCatalogResponse: public IParseable, public IResponse {
public:
    const NPCType npc;
    std::unordered_map<ItemType, item_t> catalog;

    explicit GetCatalogResponse(const NPCType& npc,
                                const std::unordered_map<ItemType, item_t>& catalog);

    std::vector<char> parse() override;

    static std::shared_ptr<GetCatalogResponse> fromProtocol(Protocol& protocol);

    void accept(ResponseVisitor& visitor) const override;
};

#endif
