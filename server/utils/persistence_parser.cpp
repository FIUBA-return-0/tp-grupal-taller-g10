#include "persistence_parser.h"

#include <filesystem>
#include <fstream>
#include <stdexcept>
#include <utility>

PersistenceParser::PersistenceParser(std::string path):
        path(std::move(path)), tbl(loadTable(this->path)) {}

toml::table PersistenceParser::loadTable(const std::string& path) {
    if (!std::filesystem::exists(path)) {
        return {};
    }
    try {
        return toml::parse_file(path);
    } catch (const toml::parse_error& e) {
        throw std::runtime_error("corrupt " + path + ": " + std::string(e.description()));
    }
}

std::unordered_map<std::string, std::string> PersistenceParser::parseExistingParties() const {
    std::unordered_map<std::string, std::string> result;
    const auto* parties = tbl["parties"].as_table();
    if (!parties) {
        return result;
    }
    for (const auto& [code, node]: *parties) {
        const auto* party = node.as_table();
        if (!party) {
            continue;
        }
        if (const auto name = (*party)["name"].value<std::string>()) {
            result.emplace(std::string(code.str()), *name);
        }
    }
    return result;
}

std::unordered_map<std::string, CharacterAppearance> PersistenceParser::parsePlayers(
        const std::string& code) const {
    std::unordered_map<std::string, CharacterAppearance> result;
    const auto* joined = tbl["parties"][code]["players"].as_table();
    if (!joined) {
        return result;
    }
    for (const auto& [name, node]: *joined) {
        const auto* p = node.as_table();
        if (!p) {
            continue;
        }
        CharacterAppearance a{};
        a.shirt = (*p)["shirt"].value_or(0);
        a.pants = (*p)["pants"].value_or(0);
        a.extra = (*p)["extra"].value_or(0);
        a.hair = (*p)["hair"].value_or(0);
        result.emplace(std::string(name.str()), a);
    }
    return result;
}

void PersistenceParser::registerParty(const std::string& code, const std::string& party_name) {
    if (!tbl["parties"].is_table()) {
        tbl.insert_or_assign("parties", toml::table{});
    }
    tbl["parties"].as_table()->insert_or_assign(code, toml::table{{"name", party_name}});
    save();
}

void PersistenceParser::registerPlayer(const std::string& player_name, const std::string& code,
                                       const CharacterAppearance& character_appearance) {
    auto* party = tbl["parties"][code].as_table();
    if (!party) {
        throw std::invalid_argument("party not registered: " + code);
    }
    if (!(*party)["players"].is_table()) {
        party->insert_or_assign("players", toml::table{});
    }
    auto* joined = (*party)["players"].as_table();
    if (joined->contains(player_name)) {
        return;
    }
    joined->insert_or_assign(player_name, toml::table{{"shirt", int(character_appearance.shirt)},
                                                      {"pants", int(character_appearance.pants)},
                                                      {"extra", int(character_appearance.extra)},
                                                      {"hair", int(character_appearance.hair)}});
    save();
}

void PersistenceParser::save() const {
    std::ofstream out(path, std::ios::trunc);
    if (!out) {
        throw std::runtime_error("could not write " + path);
    }
    out << tbl;
}
