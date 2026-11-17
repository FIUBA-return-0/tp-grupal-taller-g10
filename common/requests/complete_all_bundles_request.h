#ifndef COMPLETE_ALL_BUNDLES_REQUEST_H
#define COMPLETE_ALL_BUNDLES_REQUEST_H

#include <memory>
#include <vector>

#include "../../server/visitors/request_visitor.h"
#include "../parseable.h"
#include "common/protocol.h"

#include "request.h"

class CompleteAllBundlesRequest: public IParseable, public IRequest {
public:
    CompleteAllBundlesRequest() = default;

    void accept(RequestVisitor& visitor) const override;

    std::vector<char> parse() override;
};

#endif
