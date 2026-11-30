#ifndef ORC_H
#define ORC_H
#include <vector>

#include "enemy.h"


class Orc: public Enemy {
    uint32_t group_id;

public:
    Orc(const EnemyStats& stats, const EnemyBehavior& behavior, const position_t& spawn,
        uint32_t id, uint32_t group_id);
    std::vector<item_t> takeDrops(const EnemiesConfig& config) override;
    void onDeath() override{};
    [[nodiscard]] uint32_t getGroupId() const;
};


#endif
