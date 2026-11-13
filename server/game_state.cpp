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

#include "chicken.h"
#include "cow.h"
GameState::GameState(const uint8_t game_speed, const GameConfig& config):
        time(game_speed),
        config(config),
        animal_configs(config.animals),
        next_animal_id(0),
        cows_amount(0),
        chickens_amount(0) {}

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

DayChanges GameState::update() {
    updateEnemies();
    if (time.updateTick()) {
        for (auto& player: players | std::views::values) {
            player.recoverForNewDay();
        }
        return updateCrops();
    }
    if (allPlayersSleeping()) {
        return updateDay();
    }
    return {};
}

DayChanges GameState::updateDay() {
    time.nextDay();
    for (auto& player: players | std::views::values) {
        player.recoverForNewDay();
    }
    return updateCrops();
}

DayChanges GameState::updateCrops() {
    DayChanges changes;
    for (auto& [pos, crop]: crops) {
        if (crop.getAttributes().times_watered > 0) {
            changes.dried.push_back(pos);
        }
        crop.update();

        const ItemType seed = crop.getAttributes().type;
        if (crop.justBecameReady()) {
            changes.grown.push_back({pos, seed, 2});
        } else if (crop.isHalfGrown()) {
            changes.grown.push_back({pos, seed, 1});
        }
    }
    return changes;
}

bool GameState::allPlayersSleeping() const {
    return !players.empty() &&
           std::ranges::all_of(players | std::views::values, [](const Player& p) {
               return p.isSleeping() || p.getState() == PlayerState::FAINTED;
           });
}

void GameState::removePlayer(const std::string& username) {
    players.erase(username);
    public_player_info.erase(username);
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
    auto [it, _] = players.try_emplace(username, Player(username, config.player_config));
    public_player_info[username] = it->second.position;
    if (enemies.empty()) {
        enemies.push_back(EnemyFactory::createSkeleton(config, {5, 5}));
        enemies.push_back(EnemyFactory::createOrc(config, {10, 10}));
        auto pair = EnemyFactory::createVampirePair(config, {15, 15});
        enemies.insert(enemies.end(), pair.begin(), pair.end());
    }
}


position_t GameState::move(const MoveRequest& movereq) {
    Player& p = getPlayer(movereq.getUsername());
    const auto previous = p.position;
    const uint8_t current_map = p.getCurrentMap();
    // me resta un valor por cambiar de posicion -> viene del toml.
    const position_t pos = map.at(current_map).move_player(p, movereq.offsetX(), movereq.offsetY());
    if (pos.x != previous.x || pos.y != previous.y) {
        p.setEnergy(-config.player_config.move_energy_cost);
    }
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
    farm.plant(plantreq.pos);

    crops.emplace(plantreq.pos, std::move(crop));
    player.consumeItem(player.selected_slot);
    player.setEnergy(-config.player_config.plant_energy_cost);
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
    if (!it->second.isReady()) {
        throw std::invalid_argument("crop is not ready to harvest");
    }

    player.pickUp(it->second.harvest());

    player.setEnergy(-config.player_config.harvest_energy_cost);
    crops.erase(it);
    map[static_cast<uint8_t>(ScenarioType::FARM)].harvest(harvestreq.pos);
}

std::shared_ptr<Animal> GameState::createAnimal(ItemType type) const {
    if (type == ItemType::COW) {
        return std::make_shared<Cow>(config);
    }

    if (type == ItemType::CHICKEN) {
        return std::make_shared<Chicken>(config);
    }

    throw std::invalid_argument("Invalid animal type");
}

uint8_t& GameState::animalCount(ItemType type) {
    if (type == ItemType::COW) {
        return cows_amount;
    }

    if (type == ItemType::CHICKEN) {
        return chickens_amount;
    }

    throw std::invalid_argument("Invalid animal type");
}

void GameState::addAnimals(ItemType type, uint8_t amount) {
    auto& count = animalCount(type);
    const auto& animal_config = animal_configs.at(type);

    if (amount == 0 || static_cast<unsigned>(count) + amount > animal_config.max_per_farm) {
        throw std::invalid_argument("Not enough space in the farm");
    }

    auto updated = animals;
    animal_id candidate = next_id;

    for (unsigned i = 0; i < amount; ++i) {
        const animal_id start = candidate;

        while (updated.contains(candidate)) {
            candidate = static_cast<animal_id>(candidate + 1);

            if (candidate == start) {
                throw std::overflow_error("No animal IDs available");
            }
        }

        updated.emplace(candidate, createAnimal(type));
        candidate = static_cast<animal_id>(candidate + 1);
    }

    animals.swap(updated);
    next_id = candidate;
    count += amount;
}

void GameState::removeAnimals(ItemType type, uint8_t amount) {
    auto& count = animalCount(type);

    if (amount == 0 || count < amount) {
        throw std::invalid_argument("Not enough animals");
    }

    std::vector<animal_id> ids;

    for (const auto& [id, animal]: animals) {
        if (animal->getType() == type) {
            ids.push_back(id);
        }
    }

    if (ids.size() < amount) {
        throw std::runtime_error("Inconsistent animal count");
    }

    std::sort(ids.begin(), ids.end());

    for (unsigned i = 0; i < amount; ++i) {
        animals.erase(ids[i]);
    }

    count -= amount;
}
