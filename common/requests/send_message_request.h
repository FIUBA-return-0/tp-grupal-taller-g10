#ifndef SEND_MESSAGE_REQUEST
#define SEND_MESSAGE_REQUEST

#include <memory>
#include <string>
#include <vector>

#include "../../server/visitors/request_visitor.h"
#include "../parseable.h"
#include "common/protocol.h"

#include "request.h"

class SendMessageRequest: public IParseable, public IRequest {
public:
    std::string sender;
    std::string content;
    std::string receiver;

    SendMessageRequest(const std::string& sender, const std::string& content,
                       const std::string& receiver = "");

    void accept(RequestVisitor& visitor) const override;

    static std::shared_ptr<SendMessageRequest> fromProtocol(Protocol& protocol);

    std::vector<char> parse() override;
};

#endif
