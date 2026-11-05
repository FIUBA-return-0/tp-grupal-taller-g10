#ifndef RECEIVE_MESSAGE_RESPONSE_H
#define RECEIVE_MESSAGE_RESPONSE_H

#include <memory>
#include <string>
#include <vector>

#include "../parseable.h"
#include "../protocol.h"

#include "response.h"

class ReceiveMessageResponse: public IParseable, public IResponse {
public:
    std::string sender;
    std::string content;

    ReceiveMessageResponse(const std::string& sender, const std::string& content);

    static std::shared_ptr<ReceiveMessageResponse> fromProtocol(Protocol& proto);

    std::vector<char> parse() override;
    void accept(ResponseVisitor& visitor) const override;
};

#endif
