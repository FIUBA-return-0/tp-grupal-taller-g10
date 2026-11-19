#ifndef DUNGEON_H
#define DUNGEON_H
#include <array>
#include <cstddef>
#include <cstdint>
#include <memory>
#include <vector>

#include "../entities/enemy.h"
#include "../entities/enemy_spawner.h"
#include "../entities/player.h"
#include "../map.h"
#include "../utils/id_generator.h"

struct DungeonLevel {
    std::vector<std::shared_ptr<Enemy>> enemies;
    uint32_t ticks_since_spawn = 0;
};

class Dungeon {
public:
    static constexpr std::size_t LEVEL_COUNT = 10;
    Dungeon(uint32_t interval, size_t max_enemies, uint32_t seed);

    void updateLevel(size_t index, const std::vector<Player*>& players, Map& map,
                     const std::vector<position_t>& spawn_positions, const GameConfig& config,
                     IdGenerator& global_ids);

    std::vector<enemy_t> getEnemiesInfo(size_t index) const;

    bool damageEnemy(size_t level_index, position_t pos, uint16_t dmg);
    bool hasEnemyAt(size_t level_index, const position_t& pos) const;

private:
    std::array<DungeonLevel, LEVEL_COUNT> levels;
    EnemySpawner spawner;
    uint32_t spawn_interval;
    size_t max_enemies_per_level;

    void updateEnemies(DungeonLevel& level, const std::vector<Player*>& players, const Map& map);

    std::vector<position_t> getFreePositions(const DungeonLevel& level,
                                             const std::vector<Player*>& players, const Map& map,
                                             const std::vector<position_t>& spawn_positions) const;
};

#endif
