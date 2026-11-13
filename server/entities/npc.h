#ifndef NPC_H
#define NPC_H

#include <map>
#include <set>
#include <string>
#include <unordered_map>

#include "../../common/configuration_structs.h"
#include "npc_utils/npc_attributes.h"

class NonPlayableCharacter {
public:
    explicit NonPlayableCharacter(NPCType type, const std::map<NPCType, NPCConfig>& npcs);

    NPCType getType() const;

    const std::string& getName() const;

    const std::unordered_map<ItemType, item_t>& getCatalog() const;

    int sellProduct(const ItemType& product, uint16_t balance, uint8_t ammount) const;

    bool buyProduct(const ItemType& product) const;

    item_t itemFor(const ItemType type, const uint16_t amount) const;
    std::set<std::string> onClick() const;

private:
    NPCType type;
    NPCAttributes attributes;

    bool hasCommand(const std::string& command) const;
};

#endif
