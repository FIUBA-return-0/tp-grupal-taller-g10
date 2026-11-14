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
    void collect_crops_bundle(Player& player);

private:
    uint8_t* counterFor(ItemType type);

    CropsBundle crops_bundle;
    std::unordered_set<ItemType> needed_crops;
};

#endif
