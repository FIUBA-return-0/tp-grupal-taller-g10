#ifndef NPC_ATTRIBUTES_H
#define NPC_ATTRIBUTES_H

#include <string>
#include <unordered_set>

#include "catalog.h"

enum class NPCType { Marnie, Pierre, Clint, Robin };

struct NPCAttributes {
    std::string name;
    Catalog catalog;
    std::unordered_set<std::string> commands;
};

NPCAttributes attributesOf(NPCType t);

#endif
