
#ifndef MILK_COW_REQUEST_H
#define MILK_COW_REQUEST_H

#include <cstdint>
#include <memory>
#include <string>
#include <vector>

#include "../../server/visitors/request_visitor.h"
#include "../parseable.h"
#include "../types_temp.h"
#include "common/protocol.h"

#include "request.h"

class MilkCowRequest: public IParseable, public IRequest {
public:
    position_t pos;
    std::string username;

    MilkCowRequest(position_t pos, const std::string& username);

    std::vector<char> parse() override;
    static std::shared_ptr<MilkCowRequest> fromProtocol(Protocol& protocol);
    void accept(RequestVisitor& visitor) const override;
};

#endif
