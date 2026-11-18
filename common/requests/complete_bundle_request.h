#ifndef COMPLETE_BUNDLE_REQUEST_H
#define COMPLETE_BUNDLE_REQUEST_H

#include <cstdint>
#include <memory>
#include <string>
#include <vector>

#include "../../server/visitors/request_visitor.h"
#include "../bundles.h"
#include "../parseable.h"
#include "common/protocol.h"

#include "request.h"

class CompleteBundleRequest: public IParseable, public IRequest {
public:
    std::string username;
    BundleType bundle_type;

    explicit CompleteBundleRequest(const std::string& username, BundleType bundle_type);

    void accept(RequestVisitor& visitor) const override;

    static std::shared_ptr<CompleteBundleRequest> fromProtocol(Protocol& protocol);

    std::vector<char> parse() override;
};

#endif
