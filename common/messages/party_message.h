#ifndef PARTY_MESSAGE_H
#define PARTY_MESSAGE_H
#include <string>
#include <vector>

#include "common/character_appearance.h"
#include "common/opcodes.h"
#include "common/parseable.h"

class Protocol;

class PartyMessage: public IParseable {
protected:
    std::string username;
    std::string party_name;
    Opcode op;
    CharacterAppearance appearance;

    static CharacterAppearance readAppearance(Protocol& protocol);

public:
    PartyMessage(const std::string& username, const std::string& party_name, Opcode op,
                 const CharacterAppearance& appearance);
    const std::string& getUsername() const;
    const std::string& getPartyName() const;
    const CharacterAppearance& getAppearance() const;

    std::vector<char> parse() override;
    ~PartyMessage() override = default;
};

#endif
