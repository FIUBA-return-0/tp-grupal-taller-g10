#ifndef NEW_TILE_RESPONSE_H
#define NEW_TILE_RESPONSE_H

#include <memory>
#include <set>
#include <string>
#include <vector>

#include "../parseable.h"
#include "../protocol.h"
#include "client/network/response_visitor.h"
#include "common/types_temp.h"

#include "response.h"

class NewTileResponse: public IParseable, public IResponse {
public:
    position_t pos;
    TileId tile;

    NewTileResponse(position_t pos, TileId tile);

    static std::shared_ptr<NewTileResponse> fromProtocol(Protocol& proto);

    std::vector<char> parse() override;
    void accept(ResponseVisitor& visitor) const override;
};

#endif
