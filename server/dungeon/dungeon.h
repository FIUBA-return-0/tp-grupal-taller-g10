#ifndef DUNGEON_H
#define DUNGEON_H
#include <array>
#include <cstddef>
#include <cstdint>
#include <memory>
#include <random>
#include <string>
#include <utility>
#include <vector>

#include "../entities/enemies/enemy.h"
#include "../entities/enemies/enemy_spawner.h"
#include "../entities/player.h"
#include "../entities/projectile.h"
#include "../map.h"
#include "../utils/id_generator.h"

#include "mine.h"

struct DungeonLevel {
    Map map;
    std::vector<std::shared_ptr<Enemy>> enemies;
    std::vector<Projectile> projectiles;
    Mine mine;
    uint32_t ticks_since_spawn = 0;
    uint8_t number;

    DungeonLevel(const map_t& map_ref, const editor::Catalog& catalog, uint8_t number):
            map(map_ref, catalog), number(number) {}
};

struct HitResult {
    bool hit = false;
    bool killed_vampire_pair = false;
    bool killed_skeleton = false;
    std::optional<uint32_t> group_id_hit;
};

class Dungeon {
public:
    Dungeon(const Dungeon&) = delete;
    Dungeon& operator=(const Dungeon&) = delete;
    static constexpr std::size_t LEVEL_COUNT = 10;
    Dungeon(uint32_t interval, size_t max_enemies, uint32_t seed, const std::vector<map_t>& maps,
            const editor::Catalog& catalog);

    std::vector<map_t> getMaps() const;

    void updateLevel(DungeonLevel& level, const std::vector<Player*>& players,
                     const GameConfig& config, IdGenerator& global_ids);

    std::vector<enemy_t> getEnemiesInfo(const std::string& level_name);
    const std::vector<Projectile>& getProjectiles(const std::string& level_name);
    DungeonLevel& getLevelFromName(const std::string& string);
    const std::vector<DungeonLevel>& getLevels() const;
    void getState(FullState& full_state, const Player& recipient);

    position_t move(Player& player, int16_t offset_x, int16_t offset_y);

    void update(const std::vector<Player*>& players, const GameConfig& config,
                IdGenerator& global_id);
    bool hasSkullAt(const std::string& level_name);

    static HitResult damageEnemy(const DungeonLevel& level, position_t pos, uint16_t dmg);
    static bool hasEnemyAt(const DungeonLevel& level, const position_t& pos);

    void generateMinerals(const GameConfig& config);
    static bool hasMineralAt(const DungeonLevel& level, const position_t& pos);
    // un golpe de pico; si el mineral se termina de picar deja el drop en su celda
    void hitMineral(DungeonLevel& level, const Player& player, const position_t& mineral_pos,
                    const std::vector<Player*>& level_players, const GameConfig& config,
                    IdGenerator& global_ids);

private:
    static constexpr size_t MINERALS_PER_ROOM = 12;

    std::vector<DungeonLevel> levels;
    EnemySpawner spawner;
    std::mt19937 rng;
    uint32_t spawn_interval;
    size_t max_enemies_per_level;

    static std::vector<position_t> getWalkablePositions(const DungeonLevel& level);
    static void updateEnemies(DungeonLevel& level, const std::vector<Player*>& players,
                              IdGenerator& global_ids);
    static bool canEnemyMoveTo(const DungeonLevel& level, const Enemy& enemy, const position_t& pos,
                               const std::vector<Player*>& players);
    static void damagePlayer(const DungeonLevel& level, Player& player, uint16_t amount);
    static void executeEnemyAttack(DungeonLevel& level, IdGenerator& global_ids,
                                   std::shared_ptr<Enemy>& enemy, Player& target);
    static void updateProjectiles(DungeonLevel& level, const std::vector<Player*>& players);
    static std::vector<position_t> getFreePositions(const DungeonLevel& level,
                                                    const std::vector<Player*>& players,
                                                    const Map& map,
                                                    const std::vector<position_t>& spawn_positions);
};

#endif
