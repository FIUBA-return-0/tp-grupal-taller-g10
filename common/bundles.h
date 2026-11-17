#ifndef BUNDLES_H
#define BUNDLES_H

#include <cstdint>

enum class BundleType { CROPS, METALS, ANIMAL_PRODUCTS, MONEY };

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

struct BundlesData {
    CropsBundle crops;
    MetalsBundle metals;
    AnimalProductsBundle animal_products;
    MoneyBundle money;
};

#endif
