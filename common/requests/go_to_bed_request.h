#ifndef GO_TO_BED_REQUEST_H
#define GO_TO_BED_REQUEST_H
#include <memory>
#include <string>
#include <utility>
#include <vector>

#include "common/parseable.h"
#include "common/protocol.h"

#include "request.h"

class RequestVisitor;
class GoToBedRequest: public IRequest, public IParseable {
public:
    std::string username;

    explicit GoToBedRequest(std::string username);
    void accept(RequestVisitor& visitor) const override;
    std::vector<char> parse() override;
    static std::shared_ptr<GoToBedRequest> fromProtocol(Protocol& protocol);
};

#endif
