#ifndef JOIN_REQUEST_H
#define JOIN_REQUEST_H

#include <memory>
#include <string>
#include <vector>

#include "common/parseable.h"
#include "common/protocol.h"

#include "request.h"

class JoinRequest: public IRequest, public IParseable {
public:
    std::string username;
    std::string party_code;

    JoinRequest(std::string username, std::string party_code);

    void accept(RequestVisitor& visitor) const override;
    std::vector<char> parse() override;
    static std::shared_ptr<JoinRequest> fromProtocol(Protocol& protocol);
};

#endif
