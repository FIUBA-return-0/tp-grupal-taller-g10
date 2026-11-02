#ifndef NPC_ATTRIBUTES_H
#define NPC_ATTRIBUTES_H

#include <map>
#include <string>
#include <unordered_set>

#include "catalog.h"

struct NPCConfig;

enum class NPCType { Marnie, Pierre, Clint, Robin };

struct NPCAttributes {
    std::string name;
    Catalog catalog;
    std::unordered_set<std::string> commands;
};

NPCAttributes attributesOf(NPCType t, const std::map<NPCType, NPCConfig>& npcs);

#endif
