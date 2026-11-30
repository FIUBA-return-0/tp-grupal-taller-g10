#include "orc.h"

#include "server/constants.h"

namespace {
constexpr int SILVER_DROP_PERCENT = 20;
}  // namespace

Orc::Orc(const EnemyStats& stats, const EnemyBehavior& behavior, const position_t& spawn,
         const uint32_t id, const uint32_t group_id):
        Enemy(EnemyType::orc, stats, behavior, spawn, id), group_id(group_id) {}

std::vector<item_t> Orc::takeDrops(const EnemiesConfig& config) {
    if (!isDead() || drops_generated) {
        return {};
    }
    auto drops = Enemy::takeDrops(config);

    if (std::rand() % PERCENT_SCALE < SILVER_DROP_PERCENT) {
        drops.push_back(makeMineralDrop(ItemType::SILVER, 1));
    }

    return drops;
}
uint32_t Orc::getGroupId() const { return group_id; }
