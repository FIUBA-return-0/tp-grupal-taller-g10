#include "game_state.h"

GameState::GameState(const std::string& my_username): my_username(my_username) {}

const std::unordered_map<std::string, PlayerDTO>& GameState::getPlayers() const {
    return this->players;
}

void GameState::updatePlayer(const PlayerDTO& dto) {
    auto it = this->players.find(dto.username);

    if (it == this->players.end()) {
        this->players.emplace(dto.username, dto);
    } else {
        this->players.at(dto.username).x = dto.x;
        this->players.at(dto.username).y = dto.y;
    }
}

void GameState::updateStatus(const std::string& username, const uint8_t hp, const uint8_t energy) {
    PlayerDTO& dto = players[username];
    dto.username = username;
    dto.hp = hp;
    dto.energy = energy;
}
