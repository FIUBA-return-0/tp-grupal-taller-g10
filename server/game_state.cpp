#include "game_state.h"

#include <algorithm>
#include <iostream>
#include <memory>
#include <ranges>
#include <stdexcept>
#include <string>
#include <utility>

#include "common/requests/move_request.h"
#include "common/responses/game_state_response.h"
#include "utils/configuration.h"
#include "utils/enemy_factory.h"

Player& GameState::getPlayer(const std::string& username) {
    const auto it = players.find(username);
    if (it == players.end()) {
        throw std::invalid_argument("player not found");
    }
    return it->second;
}

GameState::GameState(const uint8_t game_speed): time(game_speed) {}

void GameState::updateTime() { time.updateTick(); }

void GameState::update() {
    time.updateTick();
    updateEnemies();
}

void GameState::updatePlayerStatus() {
    // de momento agrego que cada 5 minutos in game le saque 10 de energia.
    for (auto& p: players | std::views::values) {
        if (p.getState() == PlayerState::ALIVE) {
            p.setEnergy(-10);
        }
    }
}

void GameState::updateEnemies() {
    std::vector<position_t> targets;
    std::vector<std::string> player_names;
    for (const auto& [name, player]: players) {
        if (player.getState() == PlayerState::ALIVE) {
            targets.push_back(player.position);
            player_names.push_back(name);
        }
    }

    for (auto& enemy: enemies) {
        EnemyAction action = enemy->update(targets);

        if (action.kind == EnemyActionType::ATTACK) {
            const std::string& victim_name = player_names[action.target_idx];
            Player& victim = players.at(victim_name);
            victim.takeDamage(enemy->getDamage());
            std::cout << "enemy " << (int)enemy->getType() << "attacked " << victim_name
                      << std::endl;
        } else if (action.kind == EnemyActionType::MOVE) {
            position_t next_pos = enemy->getPosition();
            bool occupied = std::any_of(enemies.begin(), enemies.end(), [&](const auto& other) {
                return other != enemy && other->getPosition().x == next_pos.x &&
                       other->getPosition().y == next_pos.y;
            });

            if (occupied || !Map::can_move(next_pos)) {
                enemy->setPosition(enemy->getPrevPosition());
            }
        }
    }
}

std::shared_ptr<GameStateResponse> GameState::getGameState() {
    return std::make_shared<GameStateResponse>(public_player_info, time.getCurrentTime());
}

void GameState::addPlayer(const std::string& username) {
    auto [it, _] = players.try_emplace(username, Player(username));
    public_player_info[username] = it->second.position;
}

position_t GameState::move(const MoveRequest& movereq) {
    Player& p = getPlayer(movereq.getUsername());
    const position_t pos = map.move_player(p, movereq.offsetX(), movereq.offsetY());
    public_player_info[movereq.getUsername()] = pos;
    return pos;
}
