#ifndef GET_MAP_REQUEST_H
#define GET_MAP_REQUEST_H
#include <memory>
#include <string>
#include <utility>
#include <vector>

#include "common/protocol.h"
#include "common/types_temp.h"

#include "request.h"

class GetMapRequest: public IRequest, public IParseable {
public:
    std::string username;
    std::string requested_map;
    GetMapRequest(const std::string& requested, const std::string& username);
    void accept(RequestVisitor& visitor) const override;
    std::vector<char> parse() override;
    static std::shared_ptr<GetMapRequest> fromProtocol(Protocol& protocol);
};

#endif
