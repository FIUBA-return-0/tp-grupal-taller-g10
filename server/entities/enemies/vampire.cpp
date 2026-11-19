#include "vampire.h"

#include <algorithm>

Vampire::Vampire(const EnemyStats& stats, const EnemyBehavior& behavior, const position_t& spawn,
                 bool female, uint32_t id):
        Enemy(EnemyType::vampire, stats, behavior, spawn, id),
        is_female(female),
        normal_damage(stats.damage),
        normal_move_ticks(behavior.ticks_per_move) {}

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
        behavior.ticks_per_move /= 2;
        if (behavior.ticks_per_move == 0)
            behavior.ticks_per_move = 1;
    } else {
        damage *= 2;
    }
}

void Vampire::calmDown() {
    is_crazy = false;
    damage = normal_damage;
    behavior.ticks_per_move = normal_move_ticks;
}

EnemyAction Vampire::update(const std::vector<position_t>& targets) {
    if (isDead()) {
        respawn_check_timer++;
        if (respawn_check_timer >= 20) {  // cada 20 ticks
            respawn_check_timer = 0;
            bool target_nearby = std::any_of(targets.begin(), targets.end(),
                                             [this](const position_t& target_pos) {
                                                 return dist(target_pos, position) <= 3;
                                             });
            if (target_nearby) {
                if (auto p = partner.lock(); p && !p->isDead()) {
                    respawnAt(position);
                    calmDown();
                    p->calmDown();
                }
            }
        }
        return {};
    }
    return Enemy::update(targets);
}

bool Vampire::isPermanentlyDead() const {
    if (!isDead())
        return false;

    auto p = partner.lock();
    return !p || p->isDead();
}
