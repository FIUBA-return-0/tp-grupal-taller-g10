#include "projectile.h"

#include <algorithm>
#include <cmath>
#include <cstdlib>

Projectile::Projectile(uint32_t id, FlameType flame, const position_t& origin,
                       const position_t& target, uint16_t damage, uint16_t ticks_per_step,
                       int max_range):
        id(id),
        flame(flame),
        origin(origin),
        position(origin),
        dx(target.x - origin.x),
        dy(target.y - origin.y),
        total(std::max(std::abs(dx), std::abs(dy))),
        max_range(max_range),
        damage(damage),
        ticks_per_step(ticks_per_step),
        step_timer(ticks_per_step) {
    if (total == 0)
        active = false;
}

// punto k de la recta origen->objetivo, se sigue de largo pasado el objetivo
position_t Projectile::positionAt(int k) const {
    const double t = static_cast<double>(k) / total;
    return {origin.x + static_cast<int>(std::lround(t * dx)),
            origin.y + static_cast<int>(std::lround(t * dy))};
}

void Projectile::update() {
    if (!active)
        return;
    if (step_timer > 0) {
        --step_timer;
        return;
    }
    step_timer = ticks_per_step - 1;
    ++step;
    if (step > max_range) {
        active = false;
        return;
    }
    position = positionAt(step);
}

void Projectile::destroy() { active = false; }

bool Projectile::isActive() const { return active; }
uint32_t Projectile::getId() const { return id; }
const position_t& Projectile::getPosition() const { return position; }
uint16_t Projectile::getDamage() const { return damage; }
FlameType Projectile::getFlame() const { return flame; }
