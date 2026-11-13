#ifndef PLANT_SEED_REQUEST_H
#define PLANT_SEED_REQUEST_H

#include <memory>
#include <string>
#include <vector>

#include "../../server/visitors/request_visitor.h"
#include "../parseable.h"
#include "../types_temp.h"
#include "common/protocol.h"

#include "request.h"

class PlantSeedRequest: public IParseable, public IRequest {
public:
    std::string username;
    position_t pos;
    ItemType seed;

    PlantSeedRequest(std::string& username, position_t pos, ItemType seed);
    std::vector<char> parse() override;
    static std::shared_ptr<PlantSeedRequest> fromProtocol(Protocol& protocol);
    void accept(RequestVisitor& visitor) const override;
};

#endif
