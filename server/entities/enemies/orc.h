#ifndef ORC_H
#define ORC_H
#include <vector>

#include "enemy.h"


class Orc: public Enemy {
public:
    Orc(const EnemyStats& stats, const EnemyBehavior& behavior, const position_t& spawn,
        uint32_t id);
    std::vector<item_t> takeDrops(const EnemiesConfig& config) override;
    void onDeath() override{};
};


#endif
