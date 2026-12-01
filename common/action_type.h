#ifndef ACTION_TYPE_H
#define ACTION_TYPE_H

#include <cstdint>

enum class ActionType : uint8_t {
    NONE = 0,
    FERTILIZE,
    PLANT,
    WATER,
    HARVEST,
    MILK_COW,
    ATTACK,
    MINE,
    PLACE_DECORATION,
    REMOVE_DECORATION,
    OPEN_CHEST,
    GO_TO_BED,
    GIFT
};
enum class ClickButton : uint8_t { LEFT = 0, RIGHT = 1 };

#endif
