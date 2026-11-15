#ifndef ORC_H
#define ORC_H
#include "enemy.h"


class Orc: public Enemy {
public:
    Orc(const EnemyStats& stats, const EnemyBehavior& behavior, const position_t& spawn,
        uint32_t id);
    void onDeath() override;
};


#endif
