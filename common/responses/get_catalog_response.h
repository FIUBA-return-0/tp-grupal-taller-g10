#ifndef GET_CATALOG_RESPONSE_H
#define GET_CATALOG_RESPONSE_H

#include <memory>
#include <string>
#include <unordered_map>
#include <utility>
#include <vector>

#include "../opcodes.h"
#include "../parseable.h"
#include "../types_temp.h"
#include "client/network/response_visitor.h"
#include "common/protocol.h"

#include "response.h"

class GetCatalogResponse: public IResponse, public IParseable {
public:
    const std::unordered_map<ItemType, item_t>& catalog;

    explicit GetCatalogResponse(const std::unordered_map<ItemType, item_t>& catalog);

    std::vector<char> parse() override;

    static std::shared_ptr<GetCatalogResponse> fromProtocol(Protocol& protocol);

    void accept(ResponseVisitor& visitor) const override;
};

#endif
