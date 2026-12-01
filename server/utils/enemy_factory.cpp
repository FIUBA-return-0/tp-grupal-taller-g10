#include "enemy_factory.h"

#include <algorithm>

#include "../entities/enemies/orc.h"
#include "../entities/enemies/skeleton.h"
#include "../entities/enemies/skull.h"
#include "../entities/enemies/vampire.h"

namespace {
constexpr double VAMPIRE_PAIR_BONUS = 1.25;
}  // namespace

std::shared_ptr<Enemy> EnemyFactory::createSkeleton(const GameConfig& config,
                                                    const position_t& spawn, uint32_t id) {
    EnemyStats stats = getStats(config, EnemyType::skeleton);
    const auto& behavior = config.enemies_config.behavior.at(EnemyType::skeleton);
    return std::make_shared<Skeleton>(stats, behavior, spawn,
                                      config.enemies_config.skeleton_revive_ticks, id);
}

std::shared_ptr<Enemy> EnemyFactory::createOrc(const GameConfig& config, const position_t& spawn,
                                               uint32_t id, uint32_t group_id) {
    EnemyStats stats = getStats(config, EnemyType::orc);
    const auto& behavior = config.enemies_config.behavior.at(EnemyType::orc);
    return std::make_shared<Orc>(stats, behavior, spawn, id, group_id);
}

std::vector<std::shared_ptr<Enemy>> EnemyFactory::createVampirePair(const GameConfig& config,
                                                                    const position_t& spawn,
                                                                    IdGenerator& global_ids) {
    EnemyStats male_stats = getStats(config, EnemyType::vampire);
    const auto& male_behavior = config.enemies_config.behavior.at(EnemyType::vampire);

    auto female_stats = male_stats;
    auto female_behavior = male_behavior;

    male_stats.damage *= VAMPIRE_PAIR_BONUS;
    female_behavior.ticks_per_move = std::max<uint16_t>(
            1, static_cast<uint16_t>(female_behavior.ticks_per_move / VAMPIRE_PAIR_BONUS));

    const auto revive_radius = config.enemies_config.vampire_revive_radius;
    auto v_male = std::make_shared<Vampire>(male_stats, male_behavior, spawn, false, revive_radius,
                                            global_ids.next());
    auto v_female = std::make_shared<Vampire>(female_stats, female_behavior,
                                              position_t{spawn.x + 1, spawn.y}, true, revive_radius,
                                              global_ids.next());

    v_male->setPartner(v_female);
    v_female->setPartner(v_male);

    std::vector<std::shared_ptr<Enemy>> pair;
    pair.push_back(v_male);
    pair.push_back(v_female);

    return pair;
}

std::shared_ptr<Enemy> EnemyFactory::createSkull(const GameConfig& config, const position_t& spawn,
                                                 FlameType flame, uint32_t id) {
    EnemyStats stats = getStats(config, EnemyType::skull);
    const auto& behavior = config.enemies_config.behavior.at(EnemyType::skull);
    FlameStats flame_stats{config.enemies_config.skull_flame_ticks_per_step,
                           config.enemies_config.skull_flame_range};
    return std::make_shared<Skull>(stats, behavior, flame_stats, spawn, flame, id);
}

EnemyStats EnemyFactory::getStats(const GameConfig& config, EnemyType type) {
    return {config.enemies_config.enemies_hp.at(type), config.enemies_config.enemies_dmg.at(type)};
}
