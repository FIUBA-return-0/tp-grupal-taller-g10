#ifndef KICK_RESPONSE_H
#define KICK_RESPONSE_H
#include <vector>

#include "common/parseable.h"

#include "response.h"


class KickResponse: public IResponse, public IParseable {
public:
    std::vector<char> parse() override;
    void accept(ResponseVisitor& visitor) const override;
};

#endif
