#ifndef PARTY_RESPONSE_H
#define PARTY_RESPONSE_H
#include <memory>
#include <string>
#include <vector>

#include "../../client/network/response_visitor.h"
#include "../messages/party_message.h"
#include "common/character_appearance.h"
#include "common/opcodes.h"

#include "response.h"

class Protocol;

class PartyResponse: public IResponse, public PartyMessage {
private:
    // codigo multijugador de la partida, para que el cliente lo muestre y se lo pase a otros
    std::string party_code;

public:
    PartyResponse(const std::string& username, const std::string& party_name, Opcode op,
                  const CharacterAppearance& appearance, const std::string& party_code);
    const std::string& getPartyCode() const;
    std::vector<char> parse() override;
    void accept(ResponseVisitor& visitor) const override;
    static std::shared_ptr<PartyResponse> fromProtocol(Protocol& protocol);
};

#endif
