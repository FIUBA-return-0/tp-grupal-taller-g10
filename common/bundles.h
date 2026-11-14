#ifndef BUNDLES_H
#define BUNDLES_H

#include <cstdint>

struct CropsBundle {
    uint8_t strawberries_amount;
    uint8_t green_onions_amount;
    uint8_t potatoes_amount;
    uint8_t pumpkins_amount;
    bool completed;
};

#endif
