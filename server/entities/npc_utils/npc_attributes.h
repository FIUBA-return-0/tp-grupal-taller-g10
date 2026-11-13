
#ifndef NPC_ATTRIBUTES_H
#define NPC_ATTRIBUTES_H

#include <cstdint>
#include <map>
#include <set>
#include <string>
#include <vector>

#include "../../../common/configuration_structs.h"

#include "catalog.h"

enum class NPCType { Marnie, Pierre, Clint, Robin };

class NPCAttributes {
public:
    NPCAttributes(std::string name, const std::vector<item_t>& products,
                  const std::set<std::string>& commands, uint16_t daily_items);

    static NPCAttributes attributesOf(NPCType type, const std::map<NPCType, NPCConfig>& npcs);

    std::string name;
    Catalog catalog;
    std::set<std::string> commands;
    std::vector<item_t> products;
    uint16_t daily_items;
};

#endif
