#ifndef SET_ENERGY_H
#define SET_ENERGY_H

#include <memory>
#include <string>
#include <vector>

#include "../../server/visitors/request_visitor.h"
#include "../parseable.h"
#include "common/protocol.h"

#include "request.h"


class SetEnergyRequest: public IRequest, public IParseable {
private:
    std::string username;
    int16_t additional_energy;

public:
    explicit SetEnergyRequest(const std::string& username, int16_t additional_energy);

    void accept(RequestVisitor& visitor) const override;

    static std::shared_ptr<SetEnergyRequest> fromProtocol(Protocol& protocol);

    std::vector<char> parse() override;
};

#endif
