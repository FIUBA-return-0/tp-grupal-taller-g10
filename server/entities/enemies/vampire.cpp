#include "vampire.h"

namespace {
// enloquecido, la hembra se mueve el doble de rapido y el macho pega el doble
constexpr int CRAZY_MULTIPLIER = 2;
}  // namespace

Vampire::Vampire(const EnemyStats& stats, const EnemyBehavior& behavior, const position_t& spawn,
                 const bool female, const uint16_t revive_radius, uint32_t id):
        Enemy(EnemyType::vampire, stats, behavior, spawn, id),
        is_female(female),
        normal_damage(stats.damage),
        normal_move_ticks(behavior.ticks_per_move),
        revive_radius(revive_radius) {}

void Vampire::setPartner(std::shared_ptr<Vampire> p) { partner = p; }

void Vampire::onDeath() {
    if (auto p = partner.lock()) {
        if (!p->isDead()) {
            p->becomeCrazy();
        }
    }
}

void Vampire::becomeCrazy() {
    if (is_crazy)
        return;
    is_crazy = true;
    if (is_female) {
        behavior.ticks_per_move /= CRAZY_MULTIPLIER;
        if (behavior.ticks_per_move == 0)
            behavior.ticks_per_move = 1;
    } else {
        damage *= CRAZY_MULTIPLIER;
    }
}

void Vampire::calmDown() {
    is_crazy = false;
    damage = normal_damage;
    behavior.ticks_per_move = normal_move_ticks;
}

void Vampire::tryRespawnOnNearbyDamage(const position_t hit_pos) {
    if (!isDead() || dist(hit_pos, position) > revive_radius)
        return;

    if (auto p = partner.lock(); p && !p->isDead()) {
        respawnAt(position);
        calmDown();
        p->calmDown();
    }
}

EnemyAction Vampire::update(const std::vector<position_t>& targets) {
    if (isDead())
        return {};
    return Enemy::update(targets);
}

bool Vampire::isPermanentlyDead() const {
    if (!isDead())
        return false;

    auto p = partner.lock();
    return !p || p->isDead();
}
