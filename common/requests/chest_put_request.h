#ifndef CHEST_PUT_REQUEST_H
#define CHEST_PUT_REQUEST_H

#include <cstdint>
#include <memory>
#include <string>
#include <vector>

#include "common/parseable.h"
#include "common/protocol.h"

#include "request.h"

class ChestPutRequest: public IRequest, public IParseable {
public:
    std::string username;
    uint8_t slot;

    ChestPutRequest(std::string username, uint8_t slot);

    void accept(RequestVisitor& visitor) const override;
    std::vector<char> parse() override;
    static std::shared_ptr<ChestPutRequest> fromProtocol(Protocol& protocol);
};

#endif
