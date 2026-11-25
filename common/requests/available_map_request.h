#ifndef AVAILABLE_MAP_REQUEST_H
#define AVAILABLE_MAP_REQUEST_H
#include <memory>
#include <string>
#include <vector>

#include "common/parseable.h"

#include "request.h"


class Protocol;
class AvailableMapRequest: public IRequest, public IParseable {

public:
    std::string username;
    explicit AvailableMapRequest(const std::string& username);
    void accept(RequestVisitor& visitor) const override;
    std::vector<char> parse() override;
    static std::shared_ptr<AvailableMapRequest> fromProtocol(Protocol& protocol);
};

#endif
