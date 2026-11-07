#ifndef OPEN_CHAT_RESPONSE_H
#define OPEN_CHAT_RESPONSE_H
#include <memory>
#include <string>
#include <utility>
#include <vector>

#include "common/parseable.h"
#include "common/protocol.h"
#include "common/types_temp.h"

#include "response.h"
class OpenChatResponse: public IParseable, public IResponse {
public:
    std::string username;
    std::vector<message_t> history;

    OpenChatResponse(const std::string& username, std::vector<message_t>&& history);
    std::vector<char> parse() override;
    void accept(ResponseVisitor& visitor) const override;
    ~OpenChatResponse() override = default;

    static std::shared_ptr<OpenChatResponse> fromProtocol(Protocol& protocol);
};

#endif
