#ifndef GET_MAP_RESPONSE_H
#define GET_MAP_RESPONSE_H
#include <memory>
#include <utility>
#include <vector>

#include "common/parseable.h"
#include "common/types_temp.h"

#include "response.h"

class Protocol;
class GetMapResponse: public IResponse, public IParseable {
public:
    map_t map;
    explicit GetMapResponse(const map_t& ref);
    std::vector<char> parse() override;
    static std::shared_ptr<GetMapResponse> fromProtocol(Protocol& protocol);
    void accept(ResponseVisitor& visitor) const override;
};

#endif
