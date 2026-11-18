#ifndef COMPLETE_ALL_BUNDLES_REQUEST_H
#define COMPLETE_ALL_BUNDLES_REQUEST_H

#include <memory>
#include <string>
#include <vector>

#include "../../server/visitors/request_visitor.h"
#include "../parseable.h"
#include "common/protocol.h"

#include "request.h"

class CompleteAllBundlesRequest: public IParseable, public IRequest {
public:
    std::string username;

    explicit CompleteAllBundlesRequest(const std::string& username);

    void accept(RequestVisitor& visitor) const override;

    static std::shared_ptr<CompleteAllBundlesRequest> fromProtocol(Protocol& protocol);

    std::vector<char> parse() override;
};

#endif
