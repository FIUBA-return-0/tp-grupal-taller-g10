#ifndef CREATE_REQUEST_H
#define CREATE_REQUEST_H
#include <memory>
#include <string>

#include "common/messages/party_message.h"
#include "common/parseable.h"
#include "common/protocol.h"

#include "request.h"

class CreateRequest: public IRequest, public PartyMessage {
public:
    CreateRequest(std::string party_name, std::string username, CharacterAppearance appearance);
    void accept(RequestVisitor& visitor) const override;
    static std::shared_ptr<CreateRequest> fromProtocol(Protocol& protocol);
};
#endif
