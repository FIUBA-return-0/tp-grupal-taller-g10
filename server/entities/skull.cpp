#include "skull.h"

Skull::Skull(const EnemyStats& stats, const EnemyBehavior& behavior, const position_t& spawn,
             const FlameType f):
        Enemy(EnemyType::skull, stats, behavior, spawn), flame(f) {
    if (flame == FlameType::GREEN) {
        this->damage *= 2;
        this->behavior.ticks_per_attack *= 2;
    }
}

void Skull::takeDamage(uint16_t) {}
