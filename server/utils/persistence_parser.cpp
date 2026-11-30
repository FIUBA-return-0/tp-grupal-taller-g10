#include "persistence_parser.h"

#include <filesystem>
#include <fstream>
#include <stdexcept>
#include <utility>

#include "server/messages.h"

PersistenceParser::PersistenceParser(std::string path):
        path(std::move(path)), tbl(loadTable(this->path)) {}

toml::table PersistenceParser::loadTable(const std::string& path) {
    if (!std::filesystem::exists(path)) {
        return {};
    }
    try {
        return toml::parse_file(path);
    } catch (const toml::parse_error& e) {
        throw std::runtime_error(CORRUPT_FILE + path + ": " + std::string(e.description()));
    }
}

std::unordered_map<std::string, std::string> PersistenceParser::parseExistingParties() const {
    std::unordered_map<std::string, std::string> result;
    const auto* all = tbl["parties"].as_table();
    if (!all) {
        return result;
    }
    for (const auto& [code, node]: *all) {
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

std::optional<std::string> PersistenceParser::parseMapId(const std::string& code) const {
    return tbl["parties"][code]["map"].value<std::string>();
}

void PersistenceParser::registerParty(const std::string& code, const std::string& party_name,
                                      const std::string& map_id) {
    if (!tbl["parties"].is_table()) {
        tbl.insert_or_assign("parties", toml::table{});
    }
    tbl["parties"].as_table()->insert_or_assign(code,
                                                toml::table{{"name", party_name}, {"map", map_id}});
    save();
}

void PersistenceParser::registerPlayer(const std::string& username, const std::string& code,
                                       const CharacterAppearance& appearance) {
    auto* party = tbl["parties"][code].as_table();
    if (!party) {
        throw std::invalid_argument(PARTY_NOT_REGISTERED + code);
    }
    if (!(*party)["players"].is_table()) {
        party->insert_or_assign("players", toml::table{});
    }
    auto* joined = (*party)["players"].as_table();
    if (joined->contains(username)) {
        return;
    }
    joined->insert_or_assign(username, toml::table{{"shirt", static_cast<int>(appearance.shirt)},
                                                   {"pants", static_cast<int>(appearance.pants)},
                                                   {"extra", static_cast<int>(appearance.extra)},
                                                   {"hair", static_cast<int>(appearance.hair)}});
    save();
}

void PersistenceParser::save() const {
    std::ofstream out(path, std::ios::trunc);
    if (!out) {
        throw std::runtime_error(COULD_NOT_WRITE + path);
    }
    out << tbl;
}
