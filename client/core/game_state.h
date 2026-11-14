#ifndef GAME_STATE_H
#define GAME_STATE_H

#include <array>
#include <cstdint>
#include <memory>
#include <string>
#include <unordered_map>
#include <vector>

#include "../../common/enemy_type.h"
#include "../../common/npc_type.h"
#include "../../common/types_temp.h"
#include "models/enemy_model.h"
#include "models/npc_model.h"
#include "models/player_model.h"

#include "positions.h"

class GameState {
private:
    OwnPlayerModel own_player_model;
    std::unordered_map<std::string, PlayerModel> players_models;
    std::unordered_map<NPCType, NPCModel> npcs;
    std::unordered_map<uint16_t, EnemyModel> enemies;
    daytime_t game_time;

    std::array<item_t, 9> hotbar{};
    uint8_t selected_slot;

public:
    GameState();

    void updateOnePlayer(const std::string& username, position_t position);
    void updateOwnPlayerStatus(const uint8_t health, const uint8_t energy);
    void reconcilePlayersModels(const std::unordered_map<std::string, position_t>& net_players);

    void updateNPC(NPCType type, position_t position);

    void reconcileEnemyModels(const std::vector<std::shared_ptr<enemy_t>>& net_enemies);

    void updateTime(const daytime_t& new_time);

    void updateHotbar(const std::array<item_t, 9>& hotbar, uint8_t selected_slot);

    void updateSelectedSlot(uint8_t selected_slot);

    const std::unordered_map<std::string, PlayerModel>& getPlayersModels() const;
    const OwnPlayerModel& getOwnPlayerModel() const;

    const std::unordered_map<NPCType, NPCModel>& getNPCModels() const;

    const std::unordered_map<uint16_t, EnemyModel>& getEnemyModels() const;

    const daytime_t& getTime() const;

    const std::array<item_t, 9>& getHotbar() const;
    uint8_t getSelectedSlot() const;
};

#endif
