#include "party_parser.h"

#include <algorithm>
#include <stdexcept>
#include <unordered_set>

PartyParser::PartyParser(std::string& party_name): TOMLParser(party_name + std::string(".toml")) {}

std::vector<SavedPlayer> PartyParser::parseJoinedPlayers() const {
    std::vector<SavedPlayer> players;

    const auto names = parseStringArray("joined_players.names");
    players.reserve(players.size() + names.size());
    std::transform(names.begin(), names.end(), std::back_inserter(players),
                   [this](const std::string& name) {
                       return SavedPlayer{name, require<int>("player_info.pos_x." + name),
                                          require<int>("player_info.pos_y." + name),
                                          require<int>("player_info.bed_x." + name),
                                          require<int>("player_info.bed_y." + name)};
                   });
    return players;
}
