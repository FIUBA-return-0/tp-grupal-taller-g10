#ifndef CROP_CHANGE_RESPONSE_H
#define CROP_CHANGE_RESPONSE_H

#include <memory>
#include <string>
#include <vector>

#include "../../client/network/response_visitor.h"
#include "../parseable.h"
#include "../types_temp.h"
#include "common/protocol.h"

#include "response.h"

class CropChangeResponse: public IParseable, public IResponse {
public:
    position_t pos;
    ItemType seed;
    uint8_t state;

    CropChangeResponse(position_t pos, ItemType seed, uint8_t state);
    std::vector<char> parse() override;
    static std::shared_ptr<CropChangeResponse> fromProtocol(Protocol& protocol);
    void accept(ResponseVisitor& visitor) const override;
};

#endif
