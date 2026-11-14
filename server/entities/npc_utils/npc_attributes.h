#ifndef NPC_ATTRIBUTES_H
#define NPC_ATTRIBUTES_H

#include <map>
#include <set>
#include <string>

#include "catalog.h"

struct NPCConfig;

// TODO pasar a common
#ifndef NPC_TYPE_H
#define NPC_TYPE_H
enum class NPCType { Marnie, Pierre, Clint, Robin };
#endif

class NPCAttributes {
public:
    NPCAttributes(std::string name, Catalog catalog, const std::set<std::string>& commands);
    std::string name;
    Catalog catalog;
    std::set<std::string> commands;
    static NPCAttributes attributesOf(NPCType t, const std::map<NPCType, NPCConfig>& npcs);
};

/* TODO: le creo una clase y lo hago static?*/


#endif
