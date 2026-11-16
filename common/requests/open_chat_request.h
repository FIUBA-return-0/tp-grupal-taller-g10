#ifndef OPEN_CHAT_REQUEST_H
#define OPEN_CHAT_REQUEST_H
#include <memory>
#include <string>
#include <vector>

#include "common/parseable.h"

#include "request.h"


class Protocol;
class RequestVisitor;
class OpenChatRequest: public IParseable, public IRequest {
    std::string requester_username;

public:
    explicit OpenChatRequest(const std::string& username);
    const std::string& getRequester() const;
    ~OpenChatRequest() override = default;
    std::vector<char> parse() override;

    static std::shared_ptr<OpenChatRequest> fromProtocol(Protocol& protocol);
    void accept(RequestVisitor& visitor) const override;
};

#endif
