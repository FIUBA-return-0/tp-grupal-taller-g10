#ifndef GAME_STATE_H
#define GAME_STATE_H

#include <array>
#include <cstdint>
#include <string>
#include <unordered_map>

#include "../../common/types_temp.h"
#include "../../server/entities/npc_utils/npc_attributes.h"
#include "../network/player_dto.h"

class GameState {
private:
    std::unordered_map<std::string, PlayerDTO> players;
    std::unordered_map<NPCType, position_t> npcs;
    daytime_t game_time;

    std::array<item_t, 9> hotbar{};
    uint8_t selected_slot;

public:
    GameState();

    void updatePlayer(const PlayerDTO& dto);

    void updateNPC(NPCType type, position_t position);

    void updateStatus(const std::string& username, uint8_t hp, uint8_t energy);

    void updateTime(const daytime_t& new_time);

    void updateHotbar(const std::array<item_t, 9>& hotbar, uint8_t selected_slot);

    void updateSelectedSlot(uint8_t selected_slot);

    const std::unordered_map<std::string, PlayerDTO>& getPlayers() const;

    const std::unordered_map<NPCType, position_t>& getNPCs() const;

    const daytime_t& getTime() const;

    const std::array<item_t, 9>& getHotbar() const;
    uint8_t getSelectedSlot() const;
};

#endif
