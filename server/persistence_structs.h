#ifndef PARTY_DATA_H
#define PARTY_DATA_H

#include <array>
#include <cstdint>
#include <optional>
#include <string>
#include <utility>
#include <vector>

#include "common/bundles.h"
#include "common/inventory_rules.h"
#include "common/npc_type.h"
#include "common/types_temp.h"

#include "constants.h"

struct PlayerData {
    std::string name;
    position_t position;
    uint16_t gold;
    std::array<item_t, INVENTORY_SLOTS> hotbar;
    uint16_t hp;
    uint16_t energy;
    std::string map_name = FARM_MAP_NAME;
};

struct CropData {
    position_t pos;
    ItemType seed;
    uint8_t days_planted;
    uint8_t times_watered;
    float care_factor;
    float time_factor;
    float luck_factor;
};

struct AnimalData {
    ItemType type;
    position_t pos;
    uint8_t days_since_produced;
    bool product_ready;
    uint16_t id;
};

struct DropData {
    std::string map;
    position_t pos;
    item_t item;
};

struct DecorationData {
    ItemType type;  // el tamano y si es solido salen de la config
    position_t origin;
    std::optional<std::string> owner;
    std::vector<std::pair<uint8_t, item_t>> chest_items;  // (celda, item); solo cofres
};

struct HouseData {
    std::string map;
    std::vector<DecorationData> decorations;  // cada mueble guarda su dueno
};

struct FarmData {
    std::vector<CropData> crops;
    std::vector<AnimalData> animals;
    std::vector<position_t> fertilized;
    std::vector<DecorationData> decorations;
};

struct NPCData {
    NPCType type;
    uint32_t daily_offset;  // rotacion del catalogo diario (Robin)
};

struct PartyData {
    uint16_t day = 1;
    bool market_bonus_active = false;
    bool market_bonus_pending = false;
    std::vector<PlayerData> players;
    FarmData farm;
    std::vector<DropData> drops;
    std::vector<NPCData> npcs;
    std::vector<HouseData> houses;
    BundlesData bundles{};
};

#endif
