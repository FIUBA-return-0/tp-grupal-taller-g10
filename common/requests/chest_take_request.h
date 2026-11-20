#ifndef CHEST_TAKE_REQUEST_H
#define CHEST_TAKE_REQUEST_H

#include <cstdint>
#include <memory>
#include <string>
#include <vector>

#include "common/parseable.h"
#include "common/protocol.h"

#include "request.h"

class ChestTakeRequest: public IRequest, public IParseable {
public:
    std::string username;
    uint8_t index;

    ChestTakeRequest(std::string username, uint8_t index);

    void accept(RequestVisitor& visitor) const override;
    std::vector<char> parse() override;
    static std::shared_ptr<ChestTakeRequest> fromProtocol(Protocol& protocol);
};

#endif
