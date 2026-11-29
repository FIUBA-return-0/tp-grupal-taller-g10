#ifndef MAP_MODEL_H
#define MAP_MODEL_H

#include <cstdint>
#include <string>
#include <vector>

#include "../../../common/item_type.h"
#include "../../../common/world/world_types.h"
#include "../positions.h"

#include "permanent_object_model.h"

struct MapModel {
    std::string name;
    uint8_t width = 0;
    uint8_t height = 0;
    std::vector<std::vector<std::string>> tiles;
    std::vector<PermanentObjectModel> objects;
};

#endif
