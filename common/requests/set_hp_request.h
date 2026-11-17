#ifndef SET_HP_H
#define SET_HP_H

#include <memory>
#include <string>
#include <vector>

#include "../../server/visitors/request_visitor.h"
#include "../parseable.h"
#include "common/protocol.h"

#include "request.h"


class SetHPRequest: public IRequest, public IParseable {
public:
    std::string username;
    int16_t new_hp;

    explicit SetHPRequest(const std::string& username, int16_t new_hp);

    void accept(RequestVisitor& visitor) const override;

    static std::shared_ptr<SetHPRequest> fromProtocol(Protocol& protocol);

    std::vector<char> parse() override;
};

#endif
