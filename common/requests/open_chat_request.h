#ifndef OPEN_CHAT_REQUEST_H
#define OPEN_CHAT_REQUEST_H
#include <string>
#include <vector>

#include "common/parseable.h"

#include "request.h"

class RequestVisitor;
class OpenChatRequest: public IParseable, public IRequest {
    std::string requester_username;

public:
    const std::string& getRequester() const;
    explicit OpenChatRequest(const std::string& username);
    ~OpenChatRequest() override = default;
    std::vector<char> parse() override;

    void accept(RequestVisitor& visitor) const override;
};

#endif
