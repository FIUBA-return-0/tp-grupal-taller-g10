#ifndef PERSISTENCE_PARSER_H
#define PERSISTENCE_PARSER_H

#include <optional>
#include <string>
#include <unordered_map>

#include <toml++/toml.hpp>

#include "../messages.h"
#include "common/character_appearance.h"
#include "common/paths.h"
#include "server/constants.h"

class PersistenceParser {
public:
    explicit PersistenceParser(std::string path = paths::data(PERSISTENCE_FILE));

    [[nodiscard]] std::unordered_map<std::string, std::string> parseExistingParties() const;

    [[nodiscard]] std::unordered_map<std::string, CharacterAppearance> parsePlayers(
            const std::string& code) const;

    [[nodiscard]] std::optional<std::string> parseMapId(const std::string& code) const;

    void registerParty(const std::string& code, const std::string& party_name,
                       const std::string& map_id);

    void registerPlayer(const std::string& username, const std::string& code,
                        const CharacterAppearance& appearance);

private:
    static toml::table loadTable(const std::string& path);
    void save() const;

    std::string path;
    toml::table tbl;
};

#endif
