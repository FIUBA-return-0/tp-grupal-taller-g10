#ifndef COMMUNITY_CENTER_H
#define COMMUNITY_CENTER_H

#include <cstdint>
#include <initializer_list>
#include <unordered_set>

#include "../common/bundles.h"
#include "entities/player.h"

class CommunityCenter {
public:
    CommunityCenter();
    bool donate_crops_bundle(Player& player);
    bool donate_metals_bundle(Player& player);
    bool donate_animal_products_bundle(Player& player);
    bool donate_money_bundle(Player& player);
    void collect_crops_bundle(Player& player);

private:
    static void donate(Player& player, ItemType type, std::initializer_list<ItemQuality> qualities,
                       uint8_t& counter, uint8_t required);

    uint8_t* cropCounterFor(ItemType type);
    uint8_t* metalCounterFor(ItemType type);
    uint8_t* animalProductCounterFor(ItemType type);

    static uint8_t metalsRequired(ItemType type);
    static uint8_t animalProductsRequired(ItemType type);

    CropsBundle crops_bundle;
    MetalsBundle metals_bundle;
    AnimalProductsBundle animal_products_bundle;
    MoneyBundle money_bundle;
    std::unordered_set<ItemType> needed_crops;
    std::unordered_set<ItemType> needed_metals;
    std::unordered_set<ItemType> needed_animal_products;
};

#endif
