#ifndef PROJECTILE_H
#define PROJECTILE_H

#include <cstdint>

#include "../../common/types_temp.h"

class Projectile {
    uint32_t id;
    FlameType flame;
    position_t origin;
    position_t position;
    int dx;
    int dy;
    int total;  // largo de la recta origen -> objetivo (chebyshev)
    int step = 0;
    int max_range;
    uint16_t damage;
    uint16_t ticks_per_step;
    uint16_t step_timer;
    bool active = true;

    position_t positionAt(int k) const;

public:
    Projectile(uint32_t id, FlameType flame, const position_t& origin, const position_t& target,
               uint16_t damage, uint16_t ticks_per_step, int max_range);

    // avanza una celda cada ticks_per_step ticks
    void update();
    void destroy();

    bool isActive() const;
    uint32_t getId() const;
    const position_t& getPosition() const;
    uint16_t getDamage() const;
    FlameType getFlame() const;
};

#endif
