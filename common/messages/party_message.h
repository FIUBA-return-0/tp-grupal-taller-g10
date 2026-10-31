#ifndef PARTY_MESSAGE_H
#define PARTY_MESSAGE_H
#include <string>
#include <vector>

#include "common/opcodes.h"
#include "common/parseable.h"
class PartyMessage: public IParseable {
protected:
    std::string username;
    std::string party_name;
    Opcode op;

public:
    PartyMessage(std::string username, std::string party_name, Opcode op);
    const std::string& getUsername() const;
    const std::string& getPartyName() const;

    std::vector<char> parse() override;
    ~PartyMessage() override = default;
};

#endif
