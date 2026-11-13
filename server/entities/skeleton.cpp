#include "skeleton.h"


Skeleton::Skeleton(const EnemyStats& stats, const EnemyBehavior& behavior, const position_t& spawn,
                   uint16_t revive_ticks):
        Enemy(EnemyType::skeleton, stats, behavior, spawn), ticks_to_revive(revive_ticks) {}

// este update se llama antes que el de Enemy. pq tiene logica previa
EnemyAction Skeleton::update(const std::vector<position_t>& targets) {
    if (isDead()) {
        respawn_timer++;
        if (respawn_timer >= ticks_to_revive) {
            respawn_timer = 0;
            respawnAt(position);
        }
        return {};
    }
    return Enemy::update(targets);
}
