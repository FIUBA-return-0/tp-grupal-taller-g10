#ifndef PATCH_H
#define PATCH_H

#include <cstdint>

#include "../../core/positions.h"
#include "../../render/texture_id.h"

struct Patch {
    WorldPosition pos;
    TextureID patch_texture;
};

#endif
