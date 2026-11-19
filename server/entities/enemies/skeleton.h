#ifndef SKELETON_H
#define SKELETON_H
#include <vector>

#include "enemy.h"

class Skeleton: public Enemy {
    uint16_t respawn_timer = 0;
    uint16_t ticks_to_revive;

public:
    Skeleton(const EnemyStats& stats, const EnemyBehavior& behavior, const position_t& spawn,
             uint16_t revive_ticks, uint32_t id);
    EnemyAction update(const std::vector<position_t>& targets) override;
    void onDeath() override{};
};


#endif
