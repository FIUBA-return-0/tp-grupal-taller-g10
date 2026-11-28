#ifndef KICK_RESPONSE_H
#define KICK_RESPONSE_H
#include <vector>

#include "common/parseable.h"

#include "response.h"


class Protocol;
class KickResponse: public IResponse, public IParseable {
public:
    std::vector<char> parse() override;
    // static std::shared_ptr<KickResponse> fromProtocol(Protocol& protocol);
    // void accept(ResponseVisitor& visitor) const override;
};

#endif
