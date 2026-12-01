#ifndef PATCH_MODEL_H
#define PATCH_MODEL_H

#include "../../../common/types_temp.h"
#include "../positions.h"

struct PatchModel {
    WorldPosition pos;
    TileId patch_tile_id;
};

#endif
