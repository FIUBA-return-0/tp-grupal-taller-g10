#include "game_state.h"

GameState::GameState(uint32_t my_id): my_id(my_id) {}

const std::unordered_map<uint32_t, PlayerDTO>& GameState::getPlayers() const {
    return this->players;
}
