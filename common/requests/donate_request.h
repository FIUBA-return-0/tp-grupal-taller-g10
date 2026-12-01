#ifndef DONATE_REQUEST_H
#define DONATE_REQUEST_H

#include <memory>
#include <string>
#include <vector>

#include "common/bundles.h"
#include "common/parseable.h"
#include "common/protocol.h"

#include "request.h"

class DonateRequest: public IRequest, public IParseable {
public:
    std::string username;
    BundleType bundle;

    DonateRequest(std::string username, BundleType bundle);

    void accept(RequestVisitor& visitor) const override;
    std::vector<char> parse() override;
    static std::shared_ptr<DonateRequest> fromProtocol(Protocol& protocol);
};

#endif
