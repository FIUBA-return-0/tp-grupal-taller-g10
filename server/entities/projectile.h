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
    int total;
    int step = 0;
    int max_range;
    uint16_t damage;
    uint16_t ticks_per_step;
    uint16_t step_timer;
    bool active = true;

    [[nodiscard]] position_t positionAt(int k) const;

public:
    Projectile(uint32_t id, FlameType flame, const position_t& origin, const position_t& target,
               uint16_t damage, uint16_t ticks_per_step, int max_range);
    void update();
    void destroy();

    [[nodiscard]] bool isActive() const;
    [[nodiscard]] uint32_t getId() const;
    [[nodiscard]] const position_t& getPosition() const;
    [[nodiscard]] uint16_t getDamage() const;
    [[nodiscard]] FlameType getFlame() const;
};

#endif
