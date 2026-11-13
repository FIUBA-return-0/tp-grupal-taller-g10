#ifndef CHARACTER_APPEARANCE_H
#define CHARACTER_APPEARANCE_H

#include <cstdint>

struct CharacterAppearance {
    static constexpr int HAIR_COUNT = 16;
    static constexpr int SHIRT_COUNT = 16;
    static constexpr int PANTS_COUNT = 12;
    static constexpr int EXTRA_COUNT = 26;
    static constexpr uint8_t NONE = 255;

    uint8_t shirt = 0;
    uint8_t pants = 0;
    uint8_t extra = NONE;
    uint8_t hair = NONE;
};

#endif
