#include "enemy_factory.h"

#include "../entities/enemies/orc.h"
#include "../entities/enemies/skeleton.h"
#include "../entities/enemies/skull.h"
#include "../entities/enemies/vampire.h"

std::shared_ptr<Enemy> EnemyFactory::createSkeleton(const GameConfig& config,
                                                    const position_t& spawn, uint32_t id) {
    EnemyStats stats = getStats(config, EnemyType::skeleton);
    EnemyBehavior behavior = getBaseBehavior(EnemyType::skeleton);
    uint16_t revive_ticks = 100;  // harcodeado ahora pero podria venir del toml
    return std::make_shared<Skeleton>(stats, behavior, spawn, revive_ticks, id);
}

std::shared_ptr<Enemy> EnemyFactory::createOrc(const GameConfig& config, const position_t& spawn,
                                               uint32_t id, uint32_t group_id) {
    EnemyStats stats = getStats(config, EnemyType::orc);
    EnemyBehavior behavior = getBaseBehavior(EnemyType::orc);
    return std::make_shared<Orc>(stats, behavior, spawn, id, group_id);
}

std::vector<std::shared_ptr<Enemy>> EnemyFactory::createVampirePair(const GameConfig& config,
                                                                    const position_t& spawn,
                                                                    IdGenerator& global_ids) {
    EnemyStats male_stats = getStats(config, EnemyType::vampire);
    EnemyBehavior male_behavior = getBaseBehavior(EnemyType::vampire);

    auto female_stats = male_stats;
    auto female_behavior = male_behavior;

    male_stats.damage *= 1.25;
    female_behavior.ticks_per_move /= 1.25;

    auto v_male =
            std::make_shared<Vampire>(male_stats, male_behavior, spawn, false, global_ids.next());
    auto v_female =
            std::make_shared<Vampire>(female_stats, female_behavior,
                                      position_t{spawn.x + 1, spawn.y}, true, global_ids.next());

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
    EnemyBehavior behavior = getBaseBehavior(EnemyType::skull);
    FlameStats flame_stats{config.enemies_config.skull_flame_ticks_per_step,
                           config.enemies_config.skull_flame_range};
    return std::make_shared<Skull>(stats, behavior, flame_stats, spawn, flame, id);
}

EnemyStats EnemyFactory::getStats(const GameConfig& config, EnemyType type) {
    return {config.enemies_config.enemies_hp.at(type), config.enemies_config.enemies_dmg.at(type)};
}

EnemyBehavior EnemyFactory::getBaseBehavior(EnemyType type) {
    switch (type) {
        case EnemyType::skeleton:  // ataca cada 1.5 s
            return {CombatType::MELEE, 10, 1, 25, 90};
        case EnemyType::orc:       // ataca cada 1.25 s
            return {CombatType::MELEE, 8, 1, 40, 75};
        case EnemyType::vampire:   // ataca cada 1 s
            return {CombatType::MELEE, 12, 1, 15, 60};
        case EnemyType::skull:     // dispara cada 2 s
            return {CombatType::RANGED, 15, 5, 30, 120};
    }
    return {CombatType::MELEE, 0, 0, 0, 0};
}
