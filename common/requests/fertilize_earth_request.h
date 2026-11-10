#ifndef FERTILIZE_EARTH_REQUEST_H
#define FERTILIZE_EARTH_REQUEST_H

#include <memory>
#include <string>
#include <vector>

#include "../../server/visitors/request_visitor.h"
#include "../parseable.h"
#include "common/protocol.h"

#include "request.h"

class FertilizeEarthRequest: public IParseable, public IRequest {
public:
    int16_t x;
    int16_t y;

    FertilizeEarthRequest(int16_t x, int16_t y);
    std::vector<char> parse() override;
    const std::string& getUsername() const;
    static std::shared_ptr<FertilizeEarthRequest> fromProtocol(Protocol& protocol);
    void accept(RequestVisitor& visitor) const override;
};

#endif
