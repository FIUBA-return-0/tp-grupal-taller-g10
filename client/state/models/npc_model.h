#ifndef NPC_MODEL_H
#define NPC_MODEL_H

#include "../../../common/npc_type.h"
#include "../positions.h"

class NPCModel {
public:
    NPCType type;
    WorldPosition position;

    NPCModel(NPCType type, WorldPosition position): type(type), position(position) {}
};

#endif
