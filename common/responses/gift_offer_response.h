#ifndef GIFT_OFFER_RESPONSE_H
#define GIFT_OFFER_RESPONSE_H

#include <memory>
#include <string>
#include <vector>

#include "client/network/response_visitor.h"
#include "common/parseable.h"
#include "common/protocol.h"
#include "common/types_temp.h"

#include "response.h"

// le llega al receptor cuando otro jugador le ofrece un regalo: el cliente muestra quien se lo
// regala y que item, con los botones de aceptar y rechazar
class GiftOfferResponse: public IResponse, public IParseable {
public:
    std::string from;
    item_t item;

    GiftOfferResponse(std::string from, const item_t& item);

    static std::shared_ptr<GiftOfferResponse> fromProtocol(Protocol& protocol);

    std::vector<char> parse() override;
    void accept(ResponseVisitor& visitor) const override;
};

#endif
