#ifndef NPC_ATTRIBUTES_H
#define NPC_ATTRIBUTES_H

#include <map>
#include <set>
#include <string>

#include "catalog.h"

struct NPCConfig;

// TODO pasar a common

enum class NPCType { Marnie, Pierre, Clint, Robin };

struct NPCAttributes {
    std::string name;
    Catalog catalog;
    std::set<std::string> commands;
};

NPCAttributes attributesOf(NPCType t, const std::map<NPCType, NPCConfig>& npcs);

#endif
