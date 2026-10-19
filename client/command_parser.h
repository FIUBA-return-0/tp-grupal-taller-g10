//
// Created by bernardo on 19/10/26.
//

#ifndef COMMAND_PARSER_H
#define COMMAND_PARSER_H
#include <cstdint>
#include <string>
#include <vector>

class CommandParser {
public:
    static std::vector<char> parse_create(uint8_t opcode, const std::string& party,
                                          const std::string& player);

    static std::vector<char> parse_join(uint8_t opcode, uint16_t party_id, uint8_t player_id,
                                        const std::string& player);

    static std::vector<char> parse_move(uint8_t opcode, uint16_t party_id, uint8_t player_id, int x,
                                        int y);
};

#endif
