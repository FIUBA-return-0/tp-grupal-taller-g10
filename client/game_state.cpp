#include "game_state.h"

GameState::GameState(const std::string& my_username): my_username(my_username) {}

const std::unordered_map<std::string, PlayerDTO>& GameState::getPlayers() const {
    return this->players;
}
