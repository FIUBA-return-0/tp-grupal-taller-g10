#ifndef MODIFY_GOLD_H
#define MODIFY_GOLD_H

#include <memory>
#include <string>
#include <vector>

#include "../../server/visitors/request_visitor.h"
#include "../parseable.h"
#include "common/protocol.h"

#include "request.h"


class ModifyGoldRequest: public IRequest, public IParseable {
private:
    std::string username;
    int16_t additional_gold;

public:
    explicit ModifyGoldRequest(const std::string& username, int16_t additional_gold);

    void accept(RequestVisitor& visitor) const override;

    static std::shared_ptr<ModifyGoldRequest> fromProtocol(Protocol& protocol);

    std::vector<char> parse() override;
};

#endif
