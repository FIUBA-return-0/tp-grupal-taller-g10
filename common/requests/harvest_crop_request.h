#ifndef HARVEST_CROP_H
#define HARVEST_CROP_H

#include <memory>
#include <string>
#include <vector>

#include "../../server/visitors/request_visitor.h"
#include "../parseable.h"
#include "common/protocol.h"

#include "request.h"

class HarvestCropRequest: public IParseable, public IRequest {
public:
    std::string username;
    position_t pos;

    HarvestCropRequest(std::string& username, position_t pos);
    std::vector<char> parse() override;
    static std::shared_ptr<HarvestCropRequest> fromProtocol(Protocol& protocol);
    void accept(RequestVisitor& visitor) const override;
};

#endif
