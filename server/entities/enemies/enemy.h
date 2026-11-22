#ifndef ENEMY_H
#define ENEMY_H

#include <cstdint>
// #include <functional>
#include <memory>
#include <optional>
#include <vector>

#include "../../../common/configuration_structs.h"
#include "../../../common/enemy_type.h"
#include "../../../common/types_temp.h"

int dist(const position_t& a, const position_t& b);

enum class CombatType : uint8_t { MELEE = 0, RANGED };

struct EnemyAction {  // que hago y contraquien
    EnemyActionType kind = EnemyActionType::NONE;
    size_t target_idx = 0;
};

struct EnemyBehavior {
    CombatType combat;
    int detection_range;
    int attack_range;
    uint16_t ticks_per_move;
    uint16_t ticks_per_attack;
};

struct EnemyStats {
    uint16_t hp;
    uint16_t damage;
};


class Enemy {
protected:
    EnemyType type;
    uint16_t hp;
    uint16_t max_hp;
    uint16_t damage;
    EnemyBehavior behavior;
    position_t position;
    position_t prev_position;
    uint16_t move_timer = 0;
    uint16_t attack_timer = 0;
    uint32_t id;
    bool drops_generated = false;
    EnemyActionType last_action = EnemyActionType::NONE;

    Enemy(EnemyType type, const EnemyStats& stats, const EnemyBehavior& behavior,
          const position_t& spawn, uint32_t id);

public:
    virtual ~Enemy() = default;

    virtual EnemyAction update(const std::vector<position_t>& targets);
    virtual void takeDamage(uint16_t amount);
    virtual void onDeath() = 0;

    bool isDead() const;
    void respawnAt(const position_t& pos);
    bool hasGeneratedDrops() const;
    void markDropsGenerated();


    EnemyType getType() const;
    const position_t& getPosition() const;
    const position_t& getPrevPosition() const;
    void setPosition(const position_t& pos);
    void setLastAction(EnemyActionType action);
    EnemyActionType getLastAction() const;
    uint16_t getHp() const;
    uint16_t getMaxHp() const;
    uint16_t getDamage() const;
    CombatType getCombatType() const;
    uint32_t getId() const;
    item_t makeMineralDrop(ItemType t, uint8_t amount);
    virtual std::vector<item_t> takeDrops(const EnemiesConfig& config);

protected:
    std::optional<size_t> findNearestTarget(const std::vector<position_t>& targets) const;
    bool stepTowards(const position_t& target);
};

#endif
