#ifndef WATER_PLANT_H
#define WATER_PLANT_H

#include <memory>
#include <string>
#include <vector>

#include "../../server/visitors/request_visitor.h"
#include "../parseable.h"
#include "common/protocol.h"

#include "request.h"

class WaterPlantRequest: public IParseable, public IRequest {
public:
    position_t pos;
    std::string username;

    explicit WaterPlantRequest(position_t pos, const std::string& username);
    std::vector<char> parse() override;
    static std::shared_ptr<WaterPlantRequest> fromProtocol(Protocol& protocol);
    void accept(RequestVisitor& visitor) const override;
};

#endif
