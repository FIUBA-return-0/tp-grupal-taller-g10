#include "dungeon.h"

#include <algorithm>
#include <iterator>
#include <random>
#include <stdexcept>
#include <string>
#include <unordered_map>
#include <utility>

#include "../entities/enemies/skull.h"
#include "../entities/enemies/vampire.h"
#include "server/entities/enemies/skeleton.h"

Dungeon::Dungeon(uint32_t interval, size_t max_enemies, uint32_t seed,
                 const std::vector<map_t>& maps, const editor::Catalog& catalog):
        spawner(seed), rng(seed), spawn_interval(interval), max_enemies_per_level(max_enemies) {
    if (maps.size() != LEVEL_COUNT)
        throw std::invalid_argument("constructor did not receive enough levels");
    if (interval == 0 || max_enemies == 0)
        throw std::invalid_argument("spawn interval and enemy limit must be positive");
    levels.reserve(LEVEL_COUNT);
    std::ranges::transform(maps, std::back_inserter(levels),
                           [&catalog](const auto& m) { return DungeonLevel(m, catalog); });
}

std::vector<map_t> Dungeon::getMaps() const {
    std::vector<map_t> res;
    res.reserve(levels.size());

    std::ranges::transform(levels, std::back_inserter(res),
                           [](const auto& level) { return level.map.getMapInfo(); });
    return res;
}


void Dungeon::updateLevel(DungeonLevel& level, const std::vector<Player*>& players,
                          const GameConfig& config, IdGenerator& global_ids) {

    auto& map = level.map;
    std::vector<Player*> level_players;

    std::ranges::copy_if(players, std::back_inserter(level_players),
                         [&map](auto* player) { return player && player->getMap() == &map; });

    for (const auto& enemy: level.enemies) {
        auto drops = enemy->takeDrops(config.enemies_config);

        for (const auto& drop: drops) {
            map.dropItem(enemy->getPosition(), dropped_item_t{global_ids.next(), drop});
        }
    }
    std::erase_if(level.enemies, [](const auto& enemy) {
        return enemy->getType() == EnemyType::orc && enemy->isDead();
    });

    // primero los proyectiles: la llama recien disparada arranca a moverse el tick siguiente
    updateProjectiles(level, level_players);
    updateEnemies(level, level_players, global_ids);

    const bool has_alive_players = std::ranges::any_of(level_players, [](const auto* player) {
        return player->getState() == PlayerState::ALIVE;
    });

    if (!has_alive_players)
        return;
    if (++level.ticks_since_spawn < spawn_interval)
        return;
    level.ticks_since_spawn = 0;

    auto free_positions =
            getFreePositions(level, level_players, level.map, level.map.getFreePositions());
    auto spawned = spawner.spawn(config, std::move(free_positions), level.enemies,
                                 max_enemies_per_level, getLevelIndex(level.map), global_ids);
    level.enemies.insert(level.enemies.end(), spawned.begin(), spawned.end());
}

std::vector<enemy_t> Dungeon::getEnemiesInfo(const std::string& level_name) {

    const auto level = std::ranges::find_if(
            levels, [level_name](const auto& l) { return l.map.getMapInfo().name == level_name; });

    const auto& enemies = level->enemies;

    std::vector<enemy_t> result;
    result.reserve(enemies.size());
    std::ranges::transform(enemies, std::back_inserter(result), [](const auto& enemy) {
        return enemy_t{enemy->getId(),    enemy->getType(),     enemy->getHp(),
                       enemy->getMaxHp(), enemy->getPosition(), enemy->getLastAction()};
    });
    return result;
}

const std::vector<Projectile>& Dungeon::getProjectiles(const std::string& level_name) {
    return getLevelFromName(level_name).projectiles;
}

DungeonLevel& Dungeon::getLevelFromName(const std::string& name) {
    const auto it = std::ranges::find_if(
            levels, [&name](const auto& l) { return l.map.getMapInfo().name == name; });
    if (it == levels.end()) {
        throw std::invalid_argument("dungeon level not found: " + name);
    }
    return *it;
}

void Dungeon::getState(FullState& full_state, const Player& recipient) {
    const auto& map_name = recipient.getMap()->getName();
    const auto enemies = getEnemiesInfo(map_name);
    full_state.enemies.reserve(enemies.size());
    std::ranges::transform(enemies, std::back_inserter(full_state.enemies),
                           [](const auto& enemy) { return std::make_shared<enemy_t>(enemy); });
    const auto& level = getLevelFromName(map_name);

    full_state.projectiles.reserve(level.projectiles.size());
    std::ranges::transform(level.projectiles, std::back_inserter(full_state.projectiles),
                           [](const auto& p) {
                               return projectile_t{p.getId(), p.getFlame(), p.getPosition()};
                           });

    const auto minerals = level.mine.info();
    full_state.minerals.reserve(minerals.size());
    std::ranges::transform(minerals, std::back_inserter(full_state.minerals),
                           [](const auto& mineral) {
                               return mineral_t{mineral.first, mineral.second};
                           });

    level.map.getState(full_state);
}

position_t Dungeon::move(Player& player, int16_t offset_x, int16_t offset_y) {
    auto& level = getLevelFromName(player.getMap()->getName());
    return level.map.move_player(player, offset_x, offset_y);
}

HitResult Dungeon::damageEnemy(const DungeonLevel& level, position_t pos, const uint16_t dmg) {
    auto& enemies = level.enemies;
    const auto target = std::ranges::find_if(
            enemies, [&](const auto& e) { return !e->isDead() && e->getPosition() == pos; });

    if (target == enemies.end())
        return {false, false, false, std::nullopt};

    (*target)->takeDamage(dmg);

    HitResult res;
    res.hit = true;
    if ((*target)->isDead()) {
        if (const auto& orc = std::dynamic_pointer_cast<Orc>(*target)) {
            res.group_id_hit = orc->getGroupId();
        }
        if (const auto& vampire = std::dynamic_pointer_cast<Vampire>(*target);
            vampire && vampire->isPermanentlyDead()) {
            res.killed_vampire_pair = vampire->isPermanentlyDead();
        }
        if (const auto& skeleton = std::dynamic_pointer_cast<Skeleton>(*target)) {
            res.killed_skeleton = true;
        }
    }

    return res;
}

void Dungeon::update(const std::vector<Player*>& players, const GameConfig& config,
                     IdGenerator& global_id) {
    for (auto& dungeon_level: levels) {
        updateLevel(dungeon_level, players, config, global_id);
    }
}
bool Dungeon::hasSkullAt(const std::string& level_name) {
    const auto& level = getLevelFromName(level_name);
    return std::ranges::any_of(level.enemies.begin(), level.enemies.end(),
                               [](const auto& e) { return e->getType() == EnemyType::skull; });
}


void Dungeon::damagePlayer(const DungeonLevel& level, Player& player, uint16_t amount) {
    if (amount == 0)
        return;

    const auto hit_pos = player.position;
    player.takeDamage(amount);

    const bool fainted = player.getState() == PlayerState::FAINTED;
    if (!fainted && !player.isBadlyHurt())
        return;

    for (const auto& enemy: level.enemies) {
        if (const auto vampire = std::dynamic_pointer_cast<Vampire>(enemy)) {
            vampire->tryRespawnOnNearbyDamage(hit_pos);
        }
    }
}

void Dungeon::updateEnemies(DungeonLevel& level, const std::vector<Player*>& players,
                            IdGenerator& global_ids) {
    const auto& map = level.map;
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
        const auto [kind, target_idx] = enemy->update(positions);
        EnemyActionType done = kind;

        if (kind == EnemyActionType::ATTACK) {
            // la skull no pega directo, dispara una llama hacia donde esta el jugador
            if (const auto skull = std::dynamic_pointer_cast<Skull>(enemy)) {
                level.projectiles.push_back(
                        skull->shoot(targets.at(target_idx)->position, global_ids.next()));
            } else {
                damagePlayer(level, *targets.at(target_idx), enemy->getDamage());
            }
        } else if (kind == EnemyActionType::MOVE) {
            const auto next = enemy->getPosition();
            // hay un enemigo donde me voy a ir ?
            const bool enemy_here = std::ranges::any_of(level.enemies, [&](const auto& other) {
                return other != enemy && other->getPosition() == next;
            });
            // idem pero con jugador
            const bool player_here = std::ranges::any_of(
                    players, [&](const auto* player) { return player->position == next; });
            if (!map.can_move(next) || enemy_here || player_here) {
                enemy->setPosition(previous);
                done = EnemyActionType::NONE;
            }
        }
        enemy->setLastAction(done);
    }
    // limpio los vampiros si ambos estan muertos
    std::erase_if(level.enemies, [](const auto& enemy) {
        auto vampire = std::dynamic_pointer_cast<Vampire>(enemy);
        return vampire && vampire->isPermanentlyDead();
    });
}

void Dungeon::updateProjectiles(DungeonLevel& level, const std::vector<Player*>& players) {
    const auto& map = level.map;
    for (auto& projectile: level.projectiles) {
        projectile.update();
        if (!projectile.isActive())
            continue;

        const auto& pos = projectile.getPosition();
        if (!map.inBound(pos) || !map.can_move(pos)) {  // choco contra pared o salio del mapa
            projectile.destroy();
            continue;
        }

        // se chequea todos los ticks, no solo cuando avanza, por si el jugador se mete en la llama
        const auto hit = std::ranges::find_if(players, [&](const auto* player) {
            return player->getState() == PlayerState::ALIVE && player->position == pos;
        });
        if (hit != players.end()) {
            damagePlayer(level, **hit, projectile.getDamage());
            projectile.destroy();
        }
    }
    std::erase_if(level.projectiles, [](const auto& p) { return !p.isActive(); });
}


std::vector<position_t> Dungeon::getFreePositions(const DungeonLevel& level,
                                                  const std::vector<Player*>& players,
                                                  const Map& map,
                                                  const std::vector<position_t>& spawn_positions) {

    std::vector<position_t> free_positions;
    for (const auto& pos: spawn_positions) {
        if (!map.can_move(pos))
            continue;
        const bool enemy_here = std::ranges::any_of(
                level.enemies, [&](const auto& enemy) { return enemy->getPosition() == pos; });
        const bool player_here = std::ranges::any_of(
                players, [&](const auto* player) { return player->position == pos; });
        if (!enemy_here && !player_here)
            free_positions.push_back(pos);
    }
    return free_positions;
}

bool Dungeon::hasEnemyAt(const DungeonLevel& level, const position_t& pos) {
    return std::ranges::any_of(
            level.enemies, [&](const auto& e) { return !e->isDead() && e->getPosition() == pos; });
}

void Dungeon::generateMinerals(const GameConfig& config) {
    for (size_t index = 0; index < levels.size(); ++index) {
        auto& level = levels[index];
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

        auto free_positions = getWalkablePositions(level);
        std::shuffle(free_positions.begin(), free_positions.end(), rng);

        std::discrete_distribution<size_t> pick(weights.begin(), weights.end());
        const size_t count = std::min(MINERALS_PER_ROOM, free_positions.size());

        for (size_t i = 0; i < count; ++i) {
            const ItemType type = types[pick(rng)];
            const position_t pos = free_positions.back();
            free_positions.pop_back();
            level.mine.placeMineral(type, pos, room, config.minerals.at(type));
            level.map.block(pos, 1, 1);
        }
    }
}

int Dungeon::getLevelIndex(const Map& map) {
    auto map_name = map.getMapInfo().name;
    return std::stoi(map_name.substr(7));  // saco la parte dedungeon y me quedo solo con el numero
}

std::vector<position_t> Dungeon::getWalkablePositions(const DungeonLevel& level) {
    const auto info = level.map.getMapInfo();
    const auto& teleports = level.map.getTeleports();

    // para que las menas no bloqueen ningun portal
    const auto near_teleport = [&teleports](const position_t& pos) {
        constexpr position_t around[] = {{0, 0}, {0, 1}, {1, 0}, {0, -1}, {-1, 0}};
        for (const auto& offset: around) {
            if (teleports.contains(pos + offset)) {
                return true;
            }
        }
        return false;
    };

    std::vector<position_t> result;
    for (int y = 0; y < info.height; ++y) {
        for (int x = 0; x < info.width; ++x) {
            if (level.map.can_move({x, y}) && !near_teleport({x, y})) {
                result.push_back({x, y});
            }
        }
    }
    return result;
}

bool Dungeon::hasMineralAt(const DungeonLevel& level, const position_t& pos) {
    return level.mine.contains(pos);
}

void Dungeon::hitMineral(DungeonLevel& level, const Player& player, const position_t& mineral_pos,
                         const std::vector<Player*>& level_players, const GameConfig& config,
                         IdGenerator& global_ids) {
    const MiningResult result = level.mine.hit(player.position, mineral_pos);
    if (!level.mine.contains(mineral_pos)) {
        level.map.unblock(mineral_pos, 1, 1);
    }
    if (result.reward) {
        level.map.dropItem(mineral_pos, dropped_item_t{global_ids.next(), *result.reward});
    }
    if (result.summon_orcs && level.enemies.size() < max_enemies_per_level) {
        auto free_positions =
                getFreePositions(level, level_players, level.map, level.map.getFreePositions());
        std::shuffle(free_positions.begin(), free_positions.end(), rng);
        const auto available_slots = max_enemies_per_level - level.enemies.size();
        free_positions.resize(std::min(free_positions.size(), available_slots));

        auto spawned = spawner.spawnOrc(config, free_positions, global_ids);
        level.enemies.insert(level.enemies.end(), spawned.begin(), spawned.end());
    }
}

const std::vector<DungeonLevel>& Dungeon::getLevels() const { return levels; }
