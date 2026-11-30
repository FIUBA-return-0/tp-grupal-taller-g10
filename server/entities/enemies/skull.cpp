#include "skull.h"

namespace {
// la llama verde pega el doble pero avanza a la mitad de velocidad
constexpr int GREEN_FLAME_MULTIPLIER = 2;
}  // namespace

Skull::Skull(const EnemyStats& stats, const EnemyBehavior& behavior, const FlameStats& flame_stats,
             const position_t& spawn, const FlameType f, uint32_t id):
        Enemy(EnemyType::skull, stats, behavior, spawn, id), flame(f), flame_stats(flame_stats) {
    if (flame == FlameType::GREEN) {
        this->damage *= GREEN_FLAME_MULTIPLIER;
        this->flame_stats.ticks_per_step *= GREEN_FLAME_MULTIPLIER;
    }
}

void Skull::takeDamage(uint16_t) {}

Projectile Skull::shoot(const position_t& target, uint32_t projectile_id) const {
    return Projectile(projectile_id, flame, position, target, damage, flame_stats.ticks_per_step,
                      flame_stats.range);
}

FlameType Skull::getFlame() const { return flame; }
