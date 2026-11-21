#ifndef FINISH_GAME_RESPONSE_H
#define FINISH_GAME_RESPONSE_H

#include <memory>
#include <vector>

#include "client/network/response_visitor.h"
#include "common/parseable.h"
#include "common/protocol.h"

#include "response.h"

// se manda a todos los jugadores cuando se completa el centro comunitario
class FinishGameResponse: public IResponse, public IParseable {
public:
    FinishGameResponse() = default;

    static std::shared_ptr<FinishGameResponse> fromProtocol(Protocol& protocol);

    std::vector<char> parse() override;
    void accept(ResponseVisitor& visitor) const override;
};

#endif
