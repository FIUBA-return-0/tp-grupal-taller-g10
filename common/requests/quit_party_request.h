#ifndef QUIT_PARTY_REQUEST_H
#define QUIT_PARTY_REQUEST_H

#include <memory>
#include <string>
#include <vector>

#include "common/parseable.h"

#include "request.h"

class Protocol;
class RequestVisitor;

class QuitPartyRequest: public IParseable, public IRequest {
public:
    explicit QuitPartyRequest(const std::string& username);

    std::string username;

    const std::string& getRequester() const;

    std::vector<char> parse() override;

    static std::shared_ptr<QuitPartyRequest> fromProtocol(Protocol& protocol);

    void accept(RequestVisitor& visitor) const override;
};

#endif
