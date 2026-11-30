#ifndef PARTY_PARSER_H
#define PARTY_PARSER_H

#include <string>
#include <unordered_map>
#include <vector>

#include "toml_parser.h"

struct SavedPlayer {
    std::string name;
    int pos_x;
    int pos_y;
    int bed_x;
    int bed_y;
};

class PartyParser: public TOMLParser {
public:
    explicit PartyParser(const std::string& path);
    [[nodiscard]] std::vector<SavedPlayer> parseJoinedPlayers() const;
};

#endif
