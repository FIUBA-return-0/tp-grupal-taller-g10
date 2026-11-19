#include "orc.h"

Orc::Orc(const EnemyStats& stats, const EnemyBehavior& behavior, const position_t& spawn,
         uint32_t id):
        Enemy(EnemyType::orc, stats, behavior, spawn, id) {}

std::vector<item_t> Orc::takeDrops(const EnemiesConfig& config) {
    if (!isDead() || drops_generated) {
        return {};
    }
    auto drops = Enemy::takeDrops(config);

    if (std::rand() % 100 < 20) {
        drops.push_back(makeMineralDrop(ItemType::SILVER, 1));
    }

    return drops;
}
