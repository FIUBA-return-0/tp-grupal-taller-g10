#ifndef ENEMY_FACTORY_H
#define ENEMY_FACTORY_H

#include <memory>
#include <vector>

#include "../../common/configuration_structs.h"
#include "../../common/enemy_type.h"
#include "../entities/enemies/enemy.h"
#include "../entities/enemies/skull.h"

#include "id_generator.h"

class EnemyFactory {
public:
    static std::shared_ptr<Enemy> createSkeleton(const GameConfig& config, const position_t& spawn,
                                                 uint32_t id);
    static std::shared_ptr<Enemy> createOrc(const GameConfig& config, const position_t& spawn,
                                            uint32_t id, uint32_t group_id);
    static std::vector<std::shared_ptr<Enemy>> createVampirePair(const GameConfig& config,
                                                                 const position_t& spawn,
                                                                 IdGenerator& global_ids);
    static std::shared_ptr<Enemy> createSkull(const GameConfig& config, const position_t& spawn,
                                              FlameType flame, uint32_t id);

private:
    static EnemyStats getStats(const GameConfig& config, EnemyType type);
    static EnemyBehavior getBaseBehavior(EnemyType type);
};

#endif
