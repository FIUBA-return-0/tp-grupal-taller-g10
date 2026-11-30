#ifndef FARM_UPDATE_RESPONSE_H
#define FARM_UPDATE_RESPONSE_H

#include <cstdint>
#include <memory>
#include <vector>

#include "../../client/network/response_visitor.h"
#include "../parseable.h"
#include "../protocol.h"
#include "../types_temp.h"

#include "response.h"

struct TileChange {
    position_t pos;
    TileId tile;
};

struct CropState {
    position_t pos;
    ItemType seed;
    uint8_t stage;
};

class FarmUpdateResponse: public IParseable, public IResponse {
public:
    std::vector<TileChange> tiles;
    std::vector<CropState> crops;

    FarmUpdateResponse(std::vector<TileChange> tiles, std::vector<CropState> crops);

    [[nodiscard]] bool empty() const;

    static std::shared_ptr<FarmUpdateResponse> fromProtocol(Protocol& protocol);
    std::vector<char> parse() override;
    void accept(ResponseVisitor& visitor) const override;
};

#endif
