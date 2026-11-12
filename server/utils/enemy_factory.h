#ifndef ENEMY_FACTORY_H
#define ENEMY_FACTORY_H

#include <memory>
#include <vector>

#include "../../common/configuration_structs.h"
#include "../../common/enemy_type.h"
#include "../entities/enemy.h"
#include "../entities/skull.h"

class EnemyFactory {
public:
    static std::shared_ptr<Enemy> createSkeleton(const GameConfig& config, const position_t& spawn);
    static std::shared_ptr<Enemy> createOrc(const GameConfig& config, const position_t& spawn);
    static std::vector<std::shared_ptr<Enemy>> createVampirePair(const GameConfig& config,
                                                                 const position_t& spawn);
    static std::shared_ptr<Enemy> createSkull(const GameConfig& config, const position_t& spawn,
                                              FlameType flame);

private:
    static EnemyStats getStats(const GameConfig& config, EnemyType type);
    static EnemyBehavior getBaseBehavior(EnemyType type);
};

#endif
