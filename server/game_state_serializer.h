#ifndef GAME_STATE_SERIALIZER_H
#define GAME_STATE_SERIALIZER_H

#include <vector>

#include "persistence_structs.h"

class GameState;

class GameStateSerializer {
public:
    GameStateSerializer() = delete;

    [[nodiscard]] static PartyData save(const GameState& game_state);
    static void restore(GameState& game_state, const PartyData& data);

private:
    [[nodiscard]] static std::vector<DropData> dropsData(const GameState& game_state);
    static void restoreDrops(GameState& game_state, const std::vector<DropData>& drops);
    [[nodiscard]] static std::vector<PlayerData> playersData(const GameState& game_state);
    [[nodiscard]] static std::vector<HouseData> housesData(const GameState& game_state);
    static void restoreHouses(GameState& game_state, const std::vector<HouseData>& saved);
};

#endif
