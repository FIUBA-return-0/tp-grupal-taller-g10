#ifndef NPC_H
#define NPC_H

#include <map>
#include <string>

#include "npc_utils/catalog.h"
#include "npc_utils/catalog_item.h"

enum class NonPlayableCharacter { Marnie, Clint, Pierre, Robin };

struct NPCAttributes {
    std::string name;
    Catalog catalog;
};


#endif
