#ifndef OBJECT_MODEL_H
#define OBJECT_MODEL_H

#include "../../../common/types_temp.h"
#include "../../../common/world/world_types.h"
#include "../positions.h"

struct ObjectModel {
    uint32_t id;
    ItemType type;
    WorldPosition pos;
    uint8_t width;
    uint8_t height;
};

#endif
