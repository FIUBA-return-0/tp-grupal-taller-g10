#ifndef CUSTOMIZE_CHARACTER_REQUEST_H
#define CUSTOMIZE_CHARACTER_REQUEST_H

#include <memory>
#include <string>

#include "common/messages/party_message.h"
#include "common/protocol.h"

#include "request.h"

class CustomizeCharacterRequest: public PartyMessage, public IRequest {
public:
    explicit CustomizeCharacterRequest(CharacterAppearance appearance);

    void accept(RequestVisitor& visitor) const override;

    static std::shared_ptr<CustomizeCharacterRequest> fromProtocol(Protocol& protocol);
};

#endif
