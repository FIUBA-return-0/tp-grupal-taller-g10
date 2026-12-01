#ifndef EMPTY_CROP_RESPONSE_H
#define EMPTY_CROP_RESPONSE_H

#include <memory>
#include <vector>

#include "client/network/response_visitor.h"
#include "common/parseable.h"
#include "common/protocol.h"
#include "common/types_temp.h"

#include "response.h"

class EmptyCropResponse: public IParseable, public IResponse {
public:
    position_t pos;
    TileId tile;

    EmptyCropResponse(position_t pos, TileId tile);

    static std::shared_ptr<EmptyCropResponse> fromProtocol(Protocol& protocol);
    std::vector<char> parse() override;
    void accept(ResponseVisitor& visitor) const override;
};

#endif
