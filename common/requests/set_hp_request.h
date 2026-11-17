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
private:
    std::string username;
    int16_t additional_hp;

public:
    explicit SetHPRequest(const std::string& username, int16_t additional_hp);

    void accept(RequestVisitor& visitor) const override;

    static std::shared_ptr<SetHPRequest> fromProtocol(Protocol& protocol);

    std::vector<char> parse() override;
};

#endif
