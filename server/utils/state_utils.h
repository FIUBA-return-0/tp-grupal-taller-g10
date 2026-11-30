#ifndef STATE_UTILS_H
#define STATE_UTILS_H

#include <utility>
#include <vector>

#include "../../common/types_temp.h"

struct CropGrowth {
    position_t pos;
    ItemType seed;
    uint8_t stage;
};

struct DayChanges {
    std::vector<position_t> dried;
    std::vector<CropGrowth> grown;
    bool new_day = false;
    std::vector<std::pair<position_t, item_t>> drops;
};

#endif
