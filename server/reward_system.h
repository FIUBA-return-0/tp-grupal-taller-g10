#ifndef REWARD_SYSTEM_H
#define REWARD_SYSTEM_H

#include <string>
#include <unordered_map>

#include "common/bundles.h"

class CommunityCenter;
class DayManager;
class Farm;
class IdGenerator;
class Player;
struct GameConfig;
struct Reward;

class RewardSystem {
public:
    RewardSystem(CommunityCenter& community_center, Farm& farm,
                 std::unordered_map<std::string, Player>& players, IdGenerator& global_ids,
                 const GameConfig& config, DayManager& day_manager);

    void donateBundle(Player& player, BundleType bundle) const;
    void fillBundle(BundleType bundle) const;
    void fillBundles() const;
    void rewardEnemyBundleIfCompleted(bool was_completed) const;

private:
    void applyReward(const Reward& reward) const;
    void giveReward(Player& player, const Reward& reward) const;

    CommunityCenter& community_center;
    Farm& farm;
    std::unordered_map<std::string, Player>& players;
    IdGenerator& global_ids;
    const GameConfig& config;
    DayManager& day_manager;
};

#endif
