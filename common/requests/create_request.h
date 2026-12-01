#ifndef CREATE_REQUEST_H
#define CREATE_REQUEST_H

#include <memory>
#include <string>
#include <vector>

#include "common/messages/party_message.h"
#include "common/protocol.h"

#include "request.h"

class CreateRequest: public IRequest, public PartyMessage {
private:
    std::string map_id;

public:
    CreateRequest(std::string party_name, std::string username, CharacterAppearance appearance,
                  std::string map_id);

    const std::string& getMapId() const;

    std::vector<char> parse() override;
    void accept(RequestVisitor& visitor) const override;

    static std::shared_ptr<CreateRequest> fromProtocol(Protocol& protocol);
};

#endif
