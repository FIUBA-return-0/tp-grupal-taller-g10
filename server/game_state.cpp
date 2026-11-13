#include "game_state.h"

#include <iostream>
#include <memory>
#include <ranges>
#include <stdexcept>
#include <string>
#include <utility>

#include "common/requests/fertilize_earth_request.h"
#include "common/requests/move_request.h"
#include "common/requests/plant_seed_request.h"
#include "common/responses/game_state_response.h"
#include "common/types_temp.h"
GameState::GameState(const uint8_t game_speed): time(game_speed) {}

Player& GameState::getPlayer(const std::string& username) {
    const auto it = players.find(username);
    if (it == players.end()) {
        throw std::invalid_argument("player not found");
    }
    return it->second;
}
map_t GameState::getMapInfo(ScenarioType requested) {
    return map[static_cast<uint8_t>(requested)].getMapInfo();
}

void GameState::setMap(const std::vector<scenario>& maps) {
    if (map.empty()) {
        map.resize(scenarioType.size(), Map({0, 0, {}}));
    }
    for (const auto& s: maps) {
        map.at(static_cast<uint8_t>(s.type)) = Map(s.map);
    }
}

void GameState::updateTime() { time.updateTick(); }

void GameState::updatePlayerStatus() {
    // de momento agrego que cada 5 minutos in game le saque 10 de energia.
    for (auto& p: players | std::views::values) {
        if (p.getState() == PlayerState::ALIVE) {
            p.setEnergy(-10);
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
    const uint8_t current_map = p.getCurrentMap();
    const position_t pos = map.at(current_map).move_player(p, movereq.offsetX(), movereq.offsetY());
    public_player_info[movereq.getUsername()] = pos;
    return pos;
}

void GameState::fertilize(const FertilizeEarthRequest& fertilizereq) {
    Map& farm = map[static_cast<uint8_t>(ScenarioType::FARM)];
    position_t pos = position_t{fertilizereq.x, fertilizereq.y};
    farm.fertilize(pos);
}

void GameState::plant(const PlantSeedRequest& plantreq) {
    Map& farm = map[static_cast<uint8_t>(ScenarioType::FARM)];
    farm.plant(plantreq.pos, plantreq.seed);
}
