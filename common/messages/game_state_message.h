#ifndef GAME_STATE_MESSAGE_H
#define GAME_STATE_MESSAGE_H

#include <string>
#include <unordered_map>
#include <utility>
#include <vector>

// #include "common/item_type.h"
#include "common/opcodes.h"
#include "common/parseable.h"
#include "common/utils/buffer_constructor.h"

class ItemType;

class GameStateMessage: public IParseable {
protected:
    std::unordered_map<std::string, std::pair<u_int16_t, u_int16_t>> player_positions;
    u_int16_t own_health;
    u_int16_t own_energy;
    std::vector<std::pair<u_int8_t, ItemType>> hotbar;
    std::vector<std::pair<u_int8_t, ItemType>> inventory;

public:
    GameStateMessage(const std::unordered_map<std::string, std::pair<u_int16_t, u_int16_t>>&
                             player_positions,
                     u_int16_t own_health, u_int16_t own_energy,
                     const std::vector<std::pair<u_int8_t, ItemType>>& hotbar,
                     const std::vector<std::pair<u_int8_t, ItemType>>& inventory);
    std::vector<char> parse() override;
};

#endif
