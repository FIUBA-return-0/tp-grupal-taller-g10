#ifndef BUNDLES_H
#define BUNDLES_H

#include <cstdint>
#include <unordered_map>
#include <unordered_set>
#include <vector>

#include "item_type.h"

enum class BundleType { CROPS, METALS, ANIMAL_PRODUCTS, MONEY, ENEMY };

enum class BundleGoalType { CONSECUTIVE_SKELETONS, VAMPIRE_PAIR, ORC_GROUP, SKULL_NO_DAMAGE };

struct CropsBundle {
    uint8_t strawberries_amount;
    uint8_t green_onions_amount;
    uint8_t potatoes_amount;
    uint8_t pumpkins_amount;
    bool completed;
};

struct MetalsBundle {
    uint8_t coal_amount;
    uint8_t lapis_lazuli_amount;
    uint8_t silver_amount;
    uint8_t gold_amount;
    bool completed;
};

struct AnimalProductsBundle {
    uint8_t milk_amount;
    uint8_t eggs_amount;
    bool completed;
};

struct MoneyBundle {
    uint16_t gold_amount;
    bool completed;
};

struct EnemyBundle {
    std::unordered_map<uint32_t, unsigned> orc_kills_by_group;
    std::unordered_set<int> skeleton_floors;

    bool killed_consecutive_skeletons = false;
    bool killed_four_orcs_from_same_group = false;
    bool killed_vampire_pair = false;
    bool survived_skull_room = false;
};

// progreso de un item del bundle tal como lo ve el cliente: cuantos se necesitan y cuantos ya se
// donaron. En el bundle de dinero item es ItemType::NONE y los montos son oro
struct BundleItemProgress {
    ItemType item;
    uint16_t required;
    uint16_t current;
};

struct BundleGoal {
    BundleGoalType goal;
    bool done;
};

// los bundles de items usan items y dejan goals vacio; el de pelea usa goals y deja items vacio
struct BundleInfo {
    BundleType type;
    std::vector<BundleItemProgress> items;
    std::vector<BundleGoal> goals;
    bool completed;
};

struct BundlesData {
    CropsBundle crops;
    MetalsBundle metals;
    AnimalProductsBundle animal_products;
    MoneyBundle money;
    EnemyBundle enemies;
};


#endif
