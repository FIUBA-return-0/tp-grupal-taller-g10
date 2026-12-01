#ifndef CHEST_CONTENT_RESPONSE_H
#define CHEST_CONTENT_RESPONSE_H

#include <array>
#include <memory>
#include <vector>

#include "client/network/response_visitor.h"
#include "common/inventory_rules.h"
#include "common/parseable.h"
#include "common/protocol.h"
#include "common/types_temp.h"

#include "response.h"

class ChestContentResponse: public IResponse, public IParseable {
public:
    static constexpr size_t CHEST_SIZE = CHEST_SLOTS;

    std::array<item_t, CHEST_SIZE> items;

    explicit ChestContentResponse(const std::array<item_t, CHEST_SIZE>& items);

    static std::shared_ptr<ChestContentResponse> fromProtocol(Protocol& protocol);

    std::vector<char> parse() override;
    void accept(ResponseVisitor& visitor) const override;
};

#endif
