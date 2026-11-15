#ifndef PERSISTENCE_PARSER_H
#define PERSISTENCE_PARSER_H

#include <string>
#include <unordered_map>

#include <toml++/toml.hpp>

#include "../../common/character_appearance.h"

class PersistenceParser {
public:
    explicit PersistenceParser(std::string path = "persistence.toml");

    std::unordered_map<std::string, std::string> parseExistingParties() const;

    std::unordered_map<std::string, CharacterAppearance> parsePlayers(
            const std::string& code) const;

    void registerParty(const std::string& code, const std::string& party_name);

    void registerPlayer(const std::string& player_name, const std::string& code,
                        const CharacterAppearance& character_appearance);

private:
    static toml::table loadTable(const std::string& path);
    void save() const;

    std::string path;
    toml::table tbl;
};

#endif
