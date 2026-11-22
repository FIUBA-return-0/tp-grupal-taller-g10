#include "enemy.h"

#include <algorithm>
#include <cstdlib>

int dist(const position_t& a, const position_t& b) {
    return std::max(std::abs(a.x - b.x), std::abs(a.y - b.y));
}

int sign(int v) { return (v > 0) - (v < 0); }

Enemy::Enemy(const EnemyType type, const EnemyStats& stats, const EnemyBehavior& behavior,
             const position_t& spawn, uint32_t id):
        type(type),
        hp(stats.hp),
        max_hp(stats.hp),
        damage(stats.damage),
        behavior(behavior),
        position(spawn),
        prev_position(spawn),
        id(id) {}

// en un tick un enemigo puede hacer una sola de tres: moverse,atacar o quedarse tieso
EnemyAction Enemy::update(const std::vector<position_t>& targets) {
    if (isDead())
        return {};

    if (move_timer > 0)
        --move_timer;
    if (attack_timer > 0)
        --attack_timer;

    const std::optional<size_t> idx = findNearestTarget(targets);
    if (!idx)
        return {};

    const position_t& target = targets[*idx];

    if (dist(position, target) <= behavior.attack_range) {
        if (attack_timer == 0) {
            attack_timer = behavior.ticks_per_attack;
            return {EnemyActionType::ATTACK, *idx};
        }
        return {};
    }

    if (move_timer == 0 && stepTowards(target)) {
        move_timer = behavior.ticks_per_move;
        return {EnemyActionType::MOVE, *idx};
    }
    return {};
}

std::optional<size_t> Enemy::findNearestTarget(const std::vector<position_t>& targets) const {
    std::optional<size_t> best;
    int best_dist = behavior.detection_range + 1;
    for (size_t i = 0; i < targets.size(); ++i) {
        const int d = dist(position, targets[i]);
        if (d < best_dist) {
            best_dist = d;
            best = i;
        }
    }
    return best;
}

bool Enemy::stepTowards(const position_t& target) {
    prev_position = position;
    const int dx = sign(target.x - position.x);
    const int dy = sign(target.y - position.y);

    const position_t candidates[] = {{position.x + dx, position.y + dy},
                                     {position.x + dx, position.y},
                                     {position.x, position.y + dy}};
    for (const position_t& next: candidates) {
        if (next.x == position.x && next.y == position.y)
            continue;
        position = next;
        return true;
    }
    return false;
}

void Enemy::takeDamage(uint16_t amount) {
    if (isDead() || amount == 0)
        return;
    hp = amount >= hp ? 0 : hp - amount;

    if (isDead())
        onDeath();
}

bool Enemy::isDead() const { return hp == 0; }

void Enemy::respawnAt(const position_t& pos) {
    position = pos;
    hp = max_hp;
    move_timer = 0;
    attack_timer = 0;
}
bool Enemy::hasGeneratedDrops() const { return drops_generated; }
void Enemy::markDropsGenerated() { drops_generated = true; }

EnemyType Enemy::getType() const { return type; }
const position_t& Enemy::getPosition() const { return position; }
const position_t& Enemy::getPrevPosition() const { return prev_position; }
void Enemy::setPosition(const position_t& pos) { position = pos; }
void Enemy::setLastAction(EnemyActionType action) { last_action = action; }
EnemyActionType Enemy::getLastAction() const { return last_action; }
uint16_t Enemy::getHp() const { return hp; }
uint16_t Enemy::getMaxHp() const { return max_hp; }
uint16_t Enemy::getDamage() const { return damage; }
CombatType Enemy::getCombatType() const { return behavior.combat; }
uint32_t Enemy::getId() const { return id; }

item_t Enemy::makeMineralDrop(ItemType t, uint8_t amount) {
    item_t item{};
    item.category = ItemCategory::Mineral;
    item.type = t;
    item.quantity = amount;
    item.quality = ItemQuality::BASE;
    return item;
}

std::vector<item_t> Enemy::takeDrops(const EnemiesConfig& config) {
    if (!isDead() || drops_generated) {
        return {};
    }
    const auto amount = static_cast<uint8_t>(1 + std::rand() % config.gold_drop_max);
    std::vector<item_t> drops;
    drops.push_back(makeMineralDrop(ItemType::GOLD, amount));

    drops_generated = true;
    return drops;
}
