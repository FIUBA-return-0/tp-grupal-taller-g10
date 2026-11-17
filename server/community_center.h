#ifndef COMMUNITY_CENTER_H
#define COMMUNITY_CENTER_H

#include <cstdint>
#include <initializer_list>
#include <map>
#include <optional>
#include <unordered_set>
#include <utility>
#include <vector>

#include "../common/bundles.h"
#include "../common/configuration_structs.h"

#include "player.h"

struct Reward {
    std::vector<item_t> items;
    uint16_t gold = 0;
    std::vector<std::pair<ItemType, uint8_t>> animals;
    bool market_bonus = false;
};

class CommunityCenter {
public:
    explicit CommunityCenter(const std::map<ItemType, CropConfig>& crops);

    std::optional<Reward> donate_crops_bundle(Player& player);
    std::optional<Reward> donate_metals_bundle(Player& player);
    std::optional<Reward> donate_animal_products_bundle(Player& player);
    std::optional<Reward> donate_money_bundle(Player& player);

private:
    static void donate(Player& player, ItemType type, std::initializer_list<ItemQuality> qualities,
                       uint8_t& counter, uint8_t required);

    uint8_t* cropCounterFor(ItemType type);
    uint8_t* metalCounterFor(ItemType type);
    uint8_t* animalProductCounterFor(ItemType type);
    static uint8_t metalsRequired(ItemType type);
    static uint8_t animalProductsRequired(ItemType type);

    Reward cropsReward() const;
    static Reward metalsReward();
    static Reward animalProductsReward();
    static Reward moneyReward();

    CropsBundle crops_bundle;
    MetalsBundle metals_bundle;
    AnimalProductsBundle animal_products_bundle;
    MoneyBundle money_bundle;
    std::unordered_set<ItemType> needed_crops;
    std::unordered_set<ItemType> needed_metals;
    std::unordered_set<ItemType> needed_animal_products;
    std::vector<item_t> seed_reward;
};

#endif
