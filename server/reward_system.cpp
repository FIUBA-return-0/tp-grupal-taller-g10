#include "reward_system.h"

#include <algorithm>
#include <ranges>

#include "farm/farm.h"
#include "utils/id_generator.h"

#include "community_center.h"
#include "day_manager.h"
RewardSystem::RewardSystem(CommunityCenter& community_center, Farm& farm,
                           std::unordered_map<std::string, Player>& players,
                           IdGenerator& global_ids, const GameConfig& config,
                           DayManager& day_manager):
        community_center(community_center),
        farm(farm),
        players(players),
        global_ids(global_ids),
        config(config),
        day_manager(day_manager) {}

void RewardSystem::donateBundle(Player& player, BundleType bundle) const {
    if (community_center.donate(player, bundle)) {
        applyReward(community_center.collect(bundle));
    }
}
void RewardSystem::fillBundle(const BundleType bundle) const {
    if (community_center.fill(bundle)) {
        applyReward(community_center.collect(bundle));
    }
}

void RewardSystem::fillBundles() const {
    for (const Reward& reward: community_center.fillAllBundles()) {
        applyReward(reward);
    }
}
void RewardSystem::rewardEnemyBundleIfCompleted(bool was_completed) const {
    if (!was_completed && community_center.isCompleted(BundleType::ENEMY)) {
        applyReward(community_center.collect(BundleType::ENEMY));
    }
}
void RewardSystem::applyReward(const Reward& reward) const {
    for (auto& player: players | std::views::values) {
        giveReward(player, reward);
    }

    if (reward.market_bonus) {
        day_manager.grantMarketBonus();
    }
}

void RewardSystem::giveReward(Player& player, const Reward& reward) const {
    for (const item_t& item: reward.items) {
        try {
            player.give(item);
        } catch (const std::invalid_argument&) {
            auto* current_map = player.getMap();

            dropped_item_t new_drop = {global_ids.next(), item};

            current_map->dropItem(player.position, new_drop);
        }
    }

    player.boostMaxStats(reward.stats_bonus_percent, true);

    uint32_t gold = reward.gold;
    for (const auto& [type, amount]: reward.animals) {
        try {
            farm.addAnimals(type, amount);
        } catch (const std::invalid_argument&) {
            gold += uint32_t{config.animals.at(type).price} * amount;
        }
    }
    if (gold > 0) {
        player.setGold(static_cast<uint16_t>(
                std::min<uint32_t>(UINT16_MAX, uint32_t{player.getGold()} + gold)));
    }
}
