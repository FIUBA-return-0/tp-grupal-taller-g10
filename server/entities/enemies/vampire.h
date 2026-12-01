#ifndef VAMPIRE_H
#define VAMPIRE_H
#include <memory>
#include <vector>

#include "enemy.h"

class Vampire: public Enemy {
    std::weak_ptr<Vampire> partner;
    bool is_crazy = false;
    bool is_female;

    uint16_t normal_damage;
    uint16_t normal_move_ticks;
    uint16_t revive_radius;

    void calmDown();

public:
    Vampire(const EnemyStats& stats, const EnemyBehavior& behavior, const position_t& spawn,
            bool female, uint16_t revive_radius, uint32_t id);
    void tryRespawnOnNearbyDamage(position_t hit_pos);
    void setPartner(std::shared_ptr<Vampire> p);
    void onDeath() override;
    void becomeCrazy();
    EnemyAction update(const std::vector<position_t>& targets) override;
    [[nodiscard]] bool isPermanentlyDead() const;
};

#endif
