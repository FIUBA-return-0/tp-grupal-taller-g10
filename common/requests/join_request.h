#ifndef JOIN_REQUEST_H
#define JOIN_REQUEST_H

#include <cstdint>
#include <memory>
#include <string>
#include <vector>

#include "common/messages/party_message.h"
#include "common/parseable.h"
#include "common/protocol.h"

#include "request.h"


class JoinRequest: public PartyMessage, public IRequest {

public:
    JoinRequest(std::string party_name, std::string username, CharacterAppearance appearance);

    void accept(RequestVisitor& visitor) const override;

    static std::shared_ptr<JoinRequest> fromProtocol(Protocol& protocol);
};

#endif
