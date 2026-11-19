#ifndef ENEMY_SPAWNER_H
#define ENEMY_SPAWNER_H
#include <array>
#include <cstddef>
#include <cstdint>
#include <memory>
#include <random>
#include <vector>

#include "../../utils/id_generator.h"

#include "orc.h"


class EnemySpawner {

    const std::array<EnemyType, 4> enemy_types = {EnemyType::skeleton, EnemyType::orc,
                                                  EnemyType::vampire, EnemyType::skull};
    std::mt19937 random;
    int randomBetween(int min, int max);

    std::vector<std::shared_ptr<Enemy>> spawnSkeleton(const GameConfig& config,
                                                      const std::vector<position_t>& positions,
                                                      uint32_t id);
    std::vector<std::shared_ptr<Enemy>> spawnOrc(const GameConfig& config,
                                                 const std::vector<position_t>& positions,
                                                 IdGenerator& global_ids);
    std::vector<std::shared_ptr<Enemy>> spawnVampires(const GameConfig& config,
                                                      const std::vector<position_t>& positions,
                                                      IdGenerator& global_ids);
    std::vector<std::shared_ptr<Enemy>> spawnSkull(
            const GameConfig& config, const std::vector<position_t>& positions,
            const std::vector<std::shared_ptr<Enemy>>& enemies, uint32_t id);

public:
    explicit EnemySpawner(std::uint32_t seed);

    std::vector<std::shared_ptr<Enemy>> spawn(const GameConfig& config,
                                              std::vector<position_t> free_positions,
                                              const std::vector<std::shared_ptr<Enemy>>& enemies,
                                              std::size_t max_enemies, std::size_t level_index,
                                              IdGenerator& global_ids);
};

#endif
