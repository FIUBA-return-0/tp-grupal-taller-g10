#ifndef COMMUNITY_CENTER_H
#define COMMUNITY_CENTER_H

#include <cstdint>
#include <unordered_set>

#include "../common/bundles.h"

#include "player.h"

class CommunityCenter {
public:
    CommunityCenter();
    void donate_crops_bundle(Player& player);
    void donate_metals_bundle(Player& player);
    void collect_crops_bundle(Player& player);
    void collect_metals_bundle(Player& player);

private:
    uint8_t* counterFor(ItemType type);
    uint8_t* metalCounterFor(ItemType type);
    static uint8_t metalsRequired(ItemType type);

    CropsBundle crops_bundle;
    MetalsBundle metals_bundle;
    std::unordered_set<ItemType> needed_crops;
    std::unordered_set<ItemType> needed_metals;
};

#endif
