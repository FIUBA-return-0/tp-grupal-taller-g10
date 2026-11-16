#ifndef PERSISTENCE_PARSER_H
#define PERSISTENCE_PARSER_H

#include <string>
#include <unordered_map>
#include <vector>

#include "../../common/character_appearance.h"

#include "toml_parser.h"


class PersistenceParser: public TOMLParser {
public:
    PersistenceParser();
    std::unordered_map<std::string, std::string> parseExistingParties() const;
    void registerParty(const std::string& code, const std::string& party_name);
    void registerPlayer(const std::string& player_name, const std::string& code,
                        const CharacterAppearance& character_appearance);
};

#endif
