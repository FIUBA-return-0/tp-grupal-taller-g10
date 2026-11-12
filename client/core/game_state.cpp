#include "game_state.h"

namespace {
constexpr uint16_t INITIAL_DAY = 1;
constexpr uint8_t INITIAL_HOUR = 6;
constexpr uint8_t INITIAL_MINUTE = 0;
};  // namespace

GameState::GameState(): game_time{INITIAL_DAY, INITIAL_HOUR, INITIAL_MINUTE} {}

void GameState::updatePlayer(const PlayerDTO& dto) {
    auto it = this->players.find(dto.username);

    if (it == this->players.end()) {
        this->players.emplace(dto.username, dto);
    } else {
        this->players.at(dto.username).x = dto.x;
        this->players.at(dto.username).y = dto.y;
    }
}

void GameState::updateNPC(NPCType type, position_t position) {
    auto it = this->npcs.find(type);

    if (it == this->npcs.end()) {
        this->npcs.emplace(type, position);
    } else {
        this->npcs.at(type) = position;
    }
}

void GameState::updateAddEmemy(EnemyType type, WorldPosition position) {
    auto it = this->enemies.find(type);

    if (it == this->enemies.end()) {
        this->enemies.emplace(type, position);
    } else {
        this->enemies.at(type) = position;
    }
}

void GameState::updateStatus(const std::string& username, const uint8_t hp, const uint8_t energy) {
    PlayerDTO& dto = players[username];
    dto.username = username;
    dto.hp = hp;
    dto.energy = energy;
}

void GameState::updateTime(const daytime_t& new_time) { game_time = new_time; }

const daytime_t& GameState::getTime() const { return this->game_time; }

const std::unordered_map<std::string, PlayerDTO>& GameState::getPlayers() const {
    return this->players;
}

const std::unordered_map<NPCType, position_t>& GameState::getNPCs() const { return this->npcs; }

const std::unordered_map<EnemyType, WorldPosition>& GameState::getEnemies() const {
    return this->enemies;
}
