#ifndef PATCH_H
#define PATCH_H

#include <cstdint>

#include "../../render/texture_id.h"

#include "positions.h"

struct Patch {
    WorldPosition pos;
    TextureID patch_texture;
};

#endif
