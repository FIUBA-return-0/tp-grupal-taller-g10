#ifndef AVAILABLE_MAPS_RESPONSE_H
#define AVAILABLE_MAPS_RESPONSE_H
#include <memory>
#include <string>
#include <vector>

#include "common/parseable.h"

#include "response.h"

class Protocol;
class AvailableMapResponse: public IResponse, public IParseable {
public:
    std::string username;
    std::vector<std::string> available_maps;
    AvailableMapResponse(std::string username, std::vector<std::string> available_maps);
    std::vector<char> parse() override;
    void accept(ResponseVisitor& visitor) const override;
    static std::shared_ptr<AvailableMapResponse> fromProtocol(Protocol& protocol);
};

#endif
