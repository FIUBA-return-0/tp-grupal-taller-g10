#ifndef POSITIONS_H
#define POSITIONS_H

#include <cstdint>

// tiles
struct WorldPosition {
    uint16_t x;
    uint16_t y;
};

// pixels
struct WorldAssetPosition {
    int16_t x;
    int16_t y;
};

// pixels
struct ScreenPosition {
    int16_t x;
    int16_t y;
};

#endif
