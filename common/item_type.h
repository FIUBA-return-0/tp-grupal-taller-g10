#ifndef ITEM_TYPE_H
#define ITEM_TYPE_H

#include <cstdint>

enum class ItemType : uint8_t {
    NONE = 0,

    //* tools
    PICKAXE,
    SHOVEL,
    SWORD,
    WATERING_CAN,

    //* ores
    COAL,
    LAPIS_LAZULI,
    SILVER,
    GOLD,

    //* seeds
    STRAWBERRY_SEEDS,
    SPRING_ONION_SEEDS,
    POTATO_SEEDS,
    PUMPKIN_SEEDS,

    //* products
    STRAWBERRY,
    SPRING_ONION,
    POTATO,
    PUMPKIN,

    MILK,
    EGG,

    //* structures
    CHEST,
    BED
};

enum class ItemQuality : uint8_t { BASE = 0, GOOD, EXCELLENT, INCREDIBLE, PERFECT };

#endif
