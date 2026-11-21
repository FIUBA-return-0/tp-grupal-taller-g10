#ifndef LEAVE_BED_REQUEST_H
#define LEAVE_BED_REQUEST_H
#include <memory>
#include <string>
#include <utility>
#include <vector>

#include "common/parseable.h"
#include "common/protocol.h"

#include "request.h"

class RequestVisitor;
class LeaveBedRequest: public IRequest, public IParseable {
public:
    std::string username;

    explicit LeaveBedRequest(std::string username);
    void accept(RequestVisitor& visitor) const override;
    std::vector<char> parse() override;
    static std::shared_ptr<LeaveBedRequest> fromProtocol(Protocol& protcol);
};

#endif
