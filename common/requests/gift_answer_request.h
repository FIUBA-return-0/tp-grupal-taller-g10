#ifndef GIFT_ANSWER_REQUEST_H
#define GIFT_ANSWER_REQUEST_H
#include <memory>
#include <string>
#include <vector>

#include "common/parseable.h"
#include "common/protocol.h"

#include "request.h"

class RequestVisitor;
// el receptor de un regalo lo acepta o lo rechaza. No hace falta decir cual: cada jugador tiene
// a lo sumo una oferta pendiente
class GiftAnswerRequest: public IRequest, public IParseable {
public:
    std::string username;
    bool accepted;

    GiftAnswerRequest(std::string username, bool accepted);
    void accept(RequestVisitor& visitor) const override;
    std::vector<char> parse() override;
    static std::shared_ptr<GiftAnswerRequest> fromProtocol(Protocol& protocol);
};

#endif
