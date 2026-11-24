#ifndef BUNDLE_INFO_RESPONSE_H
#define BUNDLE_INFO_RESPONSE_H

#include <memory>
#include <string>
#include <vector>

#include "client/network/response_visitor.h"
#include "common/bundles.h"
#include "common/parseable.h"
#include "common/protocol.h"

#include "response.h"

// se manda al entrar a una habitacion del community center: el cliente se guarda el progreso
// del bundle de esa habitacion para mostrarlo
class BundleInfoResponse: public IResponse, public IParseable {
public:
    std::string map_name;
    BundleInfo bundle;

    BundleInfoResponse(std::string map_name, BundleInfo bundle);

    static std::shared_ptr<BundleInfoResponse> fromProtocol(Protocol& protocol);

    std::vector<char> parse() override;
    void accept(ResponseVisitor& visitor) const override;
};

#endif
