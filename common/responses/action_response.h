#ifndef ACTION_RESPONSE_H
#define ACTION_RESPONSE_H

#include <memory>
#include <string>
#include <vector>

#include "client/network/response_visitor.h"
#include "common/action_type.h"
#include "common/parseable.h"
#include "common/protocol.h"
#include "common/types_temp.h"

#include "response.h"

class ActionResponse: public IParseable, public IResponse {
public:
    std::string username;
    ActionType action;
    position_t pos;

    ActionResponse(std::string username, ActionType action, position_t pos);

    static std::shared_ptr<ActionResponse> fromProtocol(Protocol& protocol);
    std::vector<char> parse() override;
    void accept(ResponseVisitor& visitor) const override;
};

#endif
