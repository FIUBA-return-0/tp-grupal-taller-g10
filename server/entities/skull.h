#ifndef SKULL_H
#define SKULL_H
#include "enemy.h"
#include "projectile.h"

enum class FlameType { BLUE, GREEN };

struct FlameStats {
    uint16_t ticks_per_step;  // velocidad de la llama azul
    int range;
};

class Skull: public Enemy {
    FlameType flame;
    FlameStats flame_stats;

public:
    Skull(const EnemyStats& stats, const EnemyBehavior& behavior, const FlameStats& flame_stats,
          const position_t& spawn, FlameType f, uint32_t id);
    void takeDamage(uint16_t amount) override;
    void onDeath() override{};

    Projectile shoot(const position_t& target, uint32_t projectile_id) const;
    FlameType getFlame() const;
};


#endif
