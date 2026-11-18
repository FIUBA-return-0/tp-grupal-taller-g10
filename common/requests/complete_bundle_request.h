#ifndef COMPLETE_BUNDLE_REQUEST_H
#define COMPLETE_BUNDLE_REQUEST_H

#include <cstdint>
#include <memory>
#include <vector>

#include "../../server/visitors/request_visitor.h"
#include "../parseable.h"
#include "common/protocol.h"

#include "bundle.h"
#include "request.h"

class CompleteBundleRequest: public IParseable, public IRequest {
public:
    BundleType bundle_type;

    explicit CompleteBundleRequest(BundleType bundle_type);

    void accept(RequestVisitor& visitor) const override;

    static std::shared_ptr<CompleteBundleRequest> fromProtocol(Protocol& protocol);

    std::vector<char> parse() override;
};

#endif
