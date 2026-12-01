#ifndef SLEEP_REQUEST_H
#define SLEEP_REQUEST_H
#include <memory>
#include <string>
#include <utility>
#include <vector>

#include "common/parseable.h"
#include "common/protocol.h"

#include "request.h"

class RequestVisitor;
class SleepRequest: public IRequest, public IParseable {
public:
    std::string username;

    explicit SleepRequest(std::string username);
    void accept(RequestVisitor& visitor) const override;
    std::vector<char> parse() override;
    static std::shared_ptr<SleepRequest> fromProtocol(Protocol& protcol);
};

#endif
