#ifndef PARTY_DATA_H
#define PARTY_DATA_H

#include <array>
#include <cstdint>
#include <string>
#include <vector>

#include "common/bundles.h"
#include "common/types_temp.h"

struct PlayerData {
    std::string name;
    position_t position;
    uint16_t gold;
    std::array<item_t, 9> hotbar;
};

struct CropData {
    position_t pos;
    ItemType seed;
    uint8_t days_planted;
    float care_factor;
    float luck_factor;
};

struct AnimalData {
    ItemType type;
    position_t pos;
    uint8_t days_since_produced;
    bool product_ready;
};

struct PartyData {
    uint16_t day = 1;
    bool market_bonus_active = false;
    std::vector<PlayerData> players;
    std::vector<CropData> crops;
    std::vector<AnimalData> animals;
    std::vector<position_t> fertilized;
    BundlesData bundles{};
};

#endif
