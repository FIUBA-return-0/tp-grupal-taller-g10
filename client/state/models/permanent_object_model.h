#ifndef PERMANENT_OBJECT_MODEL_H
#define PERMANENT_OBJECT_MODEL_H

#include <string>

#include "../../../common/types_temp.h"
#include "../../../common/world/world_types.h"
#include "../positions.h"

struct PermanentObjectModel {
    ObjectDefinitionId type;
    WorldPosition pos;
};

#endif
