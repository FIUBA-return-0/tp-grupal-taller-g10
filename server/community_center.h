#ifndef COMMUNITY_CENTER_H
#define COMMUNITY_CENTER_H

#include "../common/bundles.h"

#include "player.h"

class CommunityCenter {
public:
    CommunityCenter();
    void donate_crops_bundle(Player& player);
    void collect_crops_bundle(Player& player);

private:
    CropsBundle crops_bundle;
};

#endif
