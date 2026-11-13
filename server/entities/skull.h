#ifndef SKULL_H
#define SKULL_H
#include "enemy.h"

enum class FlameType { BLUE, GREEN };

class Skull: public Enemy {
    FlameType flame;

public:
    Skull(const EnemyStats& stats, const EnemyBehavior& behavior, const position_t& spawn,
          FlameType f);
    void takeDamage(uint16_t amount) override;
    void onDeath() override{};
};


#endif
