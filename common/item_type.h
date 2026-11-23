#ifndef ITEM_TYPE_H
#define ITEM_TYPE_H

#include <cstdint>

enum class ItemType : uint8_t {
    NONE = 0,

    //* animals
    COW,
    CHICKEN,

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
    BED,
    CHAIR,
    TABLE,
    RUG,
    PLANT,
    TV,
    BOOKSHELF,
    POOL_TABLE,
    STATUE,
    TEDDY_BEAR,
    TELESCOPE
};

enum class ItemQuality : uint8_t { BASE = 0, GOOD, EXCELLENT, INCREDIBLE, PERFECT };

enum class ItemCategory : uint8_t {
    None = 0,
    Mineral,
    Animal,
    Seed,
    Crop,
    AnimalProducts,
    Decoration,
    Tool
};

#endif
