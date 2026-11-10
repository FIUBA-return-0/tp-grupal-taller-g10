#include "persistence_parser.h"

#include <fstream>
#include <iostream>

#include <sys/stat.h>

PersistenceParser::PersistenceParser(): TOMLParser("persistence.toml") {}

std::unordered_map<std::string, std::string> PersistenceParser::parseExistingParties() const {
    auto res = parseMap<std::string>("existing_parties");
    std::cout << res.size() << std::endl;
    return res;
}

void PersistenceParser::registerParty(const std::string& code, const std::string& party_name) {
    auto* existing = tbl.get_as<toml::table>("existing_parties");
    if (!existing) {
        existing = tbl.insert_or_assign("existing_parties", toml::table{}).first->second.as_table();
    }
    existing->insert_or_assign(code, party_name);

    std::ofstream out(path, std::ios::trunc);
    out << tbl;

    mkdir("parties", 0755);

    const std::string party_path = "parties/" + code + ".toml";
    std::ofstream party_file(party_path, std::ios::trunc);
    if (!party_file) {
        throw std::runtime_error("could not create " + party_path);
    }
    party_file << "[joined_players]\n";
}

void PersistenceParser::registerPlayer(const std::string& player_name, const std::string& code,
                                       const CharacterAppearance& character_appearance) {
    const std::string party_path = "parties/" + code + ".toml";

    try {
        const auto party = toml::parse_file(party_path);
        if (const auto* joined = party["joined_players"].as_table();
            joined && joined->contains(player_name)) {
            return;
        }
    } catch (const toml::parse_error&) {
        // TODO: Handlear
    }

    std::ofstream party_file(party_path, std::ios::app);
    if (!party_file) {
        throw std::runtime_error("could not open " + party_path);
    }
    party_file << "\n[joined_players.\"" << player_name << "\"]\n"
               << "shirt = " << static_cast<int>(character_appearance.shirt) << '\n'
               << "pants = " << static_cast<int>(character_appearance.pants) << '\n'
               << "extra = " << static_cast<int>(character_appearance.extra) << '\n'
               << "hair = " << static_cast<int>(character_appearance.hair) << '\n';
}
