#include "game_state.h"

#include <algorithm>
#include <iostream>
#include <iterator>
#include <memory>
#include <ranges>
#include <stdexcept>
#include <string>
#include <utility>

#include "common/requests/fertilize_earth_request.h"
#include "common/requests/harvest_crop_request.h"
#include "common/requests/move_request.h"
#include "common/requests/plant_seed_request.h"
#include "common/requests/water_plant_request.h"
#include "common/responses/game_state_response.h"
#include "common/types_temp.h"
#include "utils/configuration.h"
#include "utils/enemy_factory.h"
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

            // esta harcodeado pero deberia corresponder al dungeon.
            if (occupied || !map.at(static_cast<uint8_t>(ScenarioType::FARM)).can_move(next_pos)) {
                enemy->setPosition(enemy->getPrevPosition());
            }
        }
    }
}

std::shared_ptr<GameStateResponse> GameState::getGameState() {
    std::vector<std::shared_ptr<enemy_t>> protocolEnemies;
    protocolEnemies.reserve(enemies.size());
    std::transform(enemies.begin(), enemies.end(), std::back_inserter(protocolEnemies),
                   [](const auto& enemy) {
                       return std::make_shared<enemy_t>(enemy->getType(), enemy->getHp(),
                                                        enemy->getMaxHp(), enemy->getPosition());
                   });
    return std::make_shared<GameStateResponse>(public_player_info, time.getCurrentTime(),
                                               protocolEnemies);
}

void GameState::addPlayer(const std::string& username) {
    auto [it, _] = players.try_emplace(username, Player(username));
    public_player_info[username] = it->second.position;
    if (enemies.empty()) {
        GameConfig config = Configuration::getInstance()->getGameConfig();
        enemies.push_back(EnemyFactory::createSkeleton(config, {5, 5}));
        enemies.push_back(EnemyFactory::createOrc(config, {10, 10}));
        auto pair = EnemyFactory::createVampirePair(config, {15, 15});
        enemies.insert(enemies.end(), pair.begin(), pair.end());
    }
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

void GameState::plant(const PlantSeedRequest& plantreq, Crop crop) {
    Player& player = getPlayer(plantreq.username);

    const item_t* selected = player.getSelected();
    if (selected == nullptr || selected->type != plantreq.seed) {
        throw std::invalid_argument("selected slot does not hold that seed");
    }
    if (crops.contains(plantreq.pos)) {
        throw std::invalid_argument("there is already a crop here");
    }

    Map& farm = map[static_cast<uint8_t>(ScenarioType::FARM)];
    farm.plant(plantreq.pos);  // que tire invalid_argument si la tierra no está fertilizada

    crops.emplace(plantreq.pos, std::move(crop));
    player.consumeItem(player.selected_slot);
}

void GameState::water(const WaterPlantRequest& waterreq) {
    const auto it = crops.find(waterreq.pos);
    if (it == crops.end()) {
        throw std::invalid_argument("nothing to water here");
    }
    auto& crop = it->second;
    crop.water();
}

void GameState::harvest(const HarvestCropRequest& harvestreq, Player& player) {
    const auto it = crops.find(harvestreq.pos);
    if (it == crops.end()) {
        throw std::invalid_argument("no crop at that position");
    }

    const Crop& crop = it->second;
    if (!crop.isReady()) {
        throw std::invalid_argument("crop is not ready to harvest");
    }

    const Harvest harvested = crop.harvest();
    item_t* selected = player.getSelected();

    if (selected == nullptr) {
        item_t item{};
        item.type = harvested.getType();
        item.category = ItemCategory::Crop;
        item.quality = harvested.getQuality();
        item.quantity = harvested.getAmount();
        player.addItem(item);
    } else {
        if (selected->type != harvested.getType()) {
            throw std::invalid_argument("can't pick the crop up");
        }
        if (*selected->quantity + harvested.getAmount() > 50) {
            throw std::invalid_argument("not enough room in the slot");
        }
        *selected->quantity += harvested.getAmount();
    }

    crops.erase(it);
    Map& farm = map[static_cast<uint8_t>(ScenarioType::FARM)];
    farm.harvest(harvestreq.pos);
}
