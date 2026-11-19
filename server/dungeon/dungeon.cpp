#include "dungeon.h"

#include <algorithm>
#include <iterator>
#include <random>
#include <stdexcept>
#include <utility>

#include "../entities/vampire.h"

Dungeon::Dungeon(uint32_t interval, size_t max_enemies, uint32_t seed):
        spawner(seed), rng(seed), spawn_interval(interval), max_enemies_per_level(max_enemies) {
    if (interval == 0 || max_enemies == 0)
        throw std::invalid_argument("spawn interval and enemy limit must be positive");
}

void Dungeon::updateLevel(size_t index, const std::vector<Player*>& players, Map& map,
                          const std::vector<position_t>& spawn_positions, const GameConfig& config,
                          IdGenerator& global_ids) {

    auto& level = levels.at(index);

    std::vector<Player*> level_players;

    std::copy_if(players.begin(), players.end(), std::back_inserter(level_players),
                 [index](auto* player) {
                     return player &&
                            player->getCurrentMap() ==
                                    static_cast<uint8_t>(ScenarioType::DUNGEON) &&
                            player->getCurrentLevel() == index;
                 });

    for (const auto& enemy: level.enemies) {
        auto drops = enemy->takeDrops(config.enemies_config);

        for (const auto& drop: drops) {
            map.dropItem(enemy->getPosition(), dropped_item_t{global_ids.next(), drop});
        }
    }
    // lo unico que mueren son los orcos, los esqueletos y vampiros mantienen su instancia por si
    // reviven. y la skull no muere
    std::erase_if(level.enemies, [](const auto& enemy) {
        return enemy->getType() == EnemyType::orc && enemy->isDead();
    });

    updateEnemies(level, level_players, map);

    const bool has_alive_players = std::any_of(
            level_players.begin(), level_players.end(),
            [](const auto* player) { return player->getState() == PlayerState::ALIVE; });

    if (!has_alive_players)
        return;
    if (++level.ticks_since_spawn < spawn_interval)
        return;
    level.ticks_since_spawn = 0;

    auto free_positions = getFreePositions(level, level_players, map, spawn_positions);
    auto spawned = spawner.spawn(config, std::move(free_positions), level.enemies,
                                 max_enemies_per_level, index, global_ids);
    level.enemies.insert(level.enemies.end(), spawned.begin(), spawned.end());
}

std::vector<enemy_t> Dungeon::getEnemiesInfo(size_t index) const {
    const auto& enemies = levels.at(index).enemies;
    std::vector<enemy_t> result;
    result.reserve(enemies.size());
    std::transform(enemies.begin(), enemies.end(), std::back_inserter(result),
                   [](const auto& enemy) {
                       return enemy_t{enemy->getId(), enemy->getType(), enemy->getHp(),
                                      enemy->getMaxHp(), enemy->getPosition()};
                   });
    return result;
}

bool Dungeon::damageEnemy(size_t level_index, position_t pos, uint16_t dmg) {
    auto& enemies = levels.at(level_index).enemies;

    const auto target = std::find_if(enemies.begin(), enemies.end(), [&](const auto& e) {
        return !e->isDead() && e->getPosition() == pos;
    });

    if (target == enemies.end())
        return false;

    (*target)->takeDamage(dmg);
    return true;
}

void Dungeon::updateEnemies(DungeonLevel& level, const std::vector<Player*>& players,
                            const Map& map) {
    for (auto& enemy: level.enemies) {
        // el atauqe anterior pudo haber desmayado a un jugador
        std::vector<Player*> targets;
        std::vector<position_t> positions;
        for (auto* player: players) {
            if (player->getState() == PlayerState::ALIVE) {
                targets.push_back(player);
                positions.push_back(player->position);
            }
        }

        const auto previous = enemy->getPosition();
        const auto action = enemy->update(positions);

        if (action.kind == EnemyActionType::ATTACK) {
            targets.at(action.target_idx)->takeDamage(enemy->getDamage());
        } else if (action.kind == EnemyActionType::MOVE) {
            const auto next = enemy->getPosition();
            // hay un enemigo donde me voy a ir ?
            const bool enemy_here =
                    std::any_of(level.enemies.begin(), level.enemies.end(), [&](const auto& other) {
                        return other != enemy && other->getPosition() == next;
                    });
            // idem pero con jugadr
            const bool player_here =
                    std::any_of(players.begin(), players.end(),
                                [&](const auto* player) { return player->position == next; });
            if (!map.can_move(next) || enemy_here || player_here)
                enemy->setPosition(previous);
        }
    }
    // limpio los vampiros si ambos estan muertos
    std::erase_if(level.enemies, [](const auto& enemy) {
        auto vampire = std::dynamic_pointer_cast<Vampire>(enemy);
        return vampire && vampire->isPermanentlyDead();
    });
}

std::vector<position_t> Dungeon::getFreePositions(
        const DungeonLevel& level, const std::vector<Player*>& players, const Map& map,
        const std::vector<position_t>& spawn_positions) const {

    std::vector<position_t> free_positions;
    for (const auto& pos: spawn_positions) {
        if (!map.can_move(pos))
            continue;
        if (level.mine.contains(pos))
            continue;
        const bool enemy_here =
                std::any_of(level.enemies.begin(), level.enemies.end(),
                            [&](const auto& enemy) { return enemy->getPosition() == pos; });
        const bool player_here =
                std::any_of(players.begin(), players.end(),
                            [&](const auto* player) { return player->position == pos; });
        if (!enemy_here && !player_here)
            free_positions.push_back(pos);
    }
    return free_positions;
}

bool Dungeon::hasEnemyAt(const size_t level_index, const position_t& pos) const {
    const auto& enemies = levels.at(level_index).enemies;
    return std::any_of(enemies.begin(), enemies.end(),
                       [&](const auto& e) { return !e->isDead() && e->getPosition() == pos; });
}

void Dungeon::generateMinerals(const std::vector<position_t>& spawn_positions,
                               const GameConfig& config) {
    for (size_t index = 0; index < LEVEL_COUNT; ++index) {
        auto& mine = levels.at(index).mine;
        const auto room = static_cast<unsigned>(index + 1);

        std::vector<ItemType> types;
        std::vector<double> weights;
        for (const auto& [type, mineral_config]: config.minerals) {
            if (room >= mineral_config.min_room) {
                types.push_back(type);
                weights.push_back(mineral_config.spawn_weight);
            }
        }
        if (types.empty()) {
            continue;
        }

        auto free_positions = spawn_positions;
        std::shuffle(free_positions.begin(), free_positions.end(), rng);

        std::discrete_distribution<size_t> pick(weights.begin(), weights.end());
        const size_t count = std::min(MINERALS_PER_ROOM, free_positions.size());

        for (size_t i = 0; i < count; ++i) {
            const ItemType type = types[pick(rng)];
            const position_t pos = free_positions.back();
            free_positions.pop_back();
            mine.placeMineral(type, pos, room, config.minerals.at(type));
        }
    }
}

bool Dungeon::hasMineralAt(const size_t level_index, const position_t& pos) const {
    return levels.at(level_index).mine.contains(pos);
}
