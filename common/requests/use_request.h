#ifndef USE_REQUEST_H
#define USE_REQUEST_H

#include <memory>
#include <string>
#include <vector>

#include "common/action_type.h"
#include "common/parseable.h"
#include "common/protocol.h"
#include "common/types_temp.h"

#include "request.h"

class UseRequest: public IRequest, public IParseable {
public:
    std::string username;
    position_t pos;
    ClickButton button;

    UseRequest(std::string username, position_t pos, ClickButton button);

    void accept(RequestVisitor& visitor) const override;
    std::vector<char> parse() override;
    static std::shared_ptr<UseRequest> fromProtocol(Protocol& protocol);
};

#endif
