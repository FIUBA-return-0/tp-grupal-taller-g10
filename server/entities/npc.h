#ifndef NPC_H
#define NPC_H

#include <map>
#include <string>

#include "../../common/configuration_structs.h"
#include "npc_utils/npc_attributes.h"

class NonPlayableCharacter {
public:
    explicit NonPlayableCharacter(NPCType type, const std::map<NPCType, NPCConfig>& npcs);

    NPCType getType() const;

    const std::string& getName() const;

    const Catalog& getCatalog() const;

    int sellProduct(const std::string& product, int balance, size_t ammount) const;

    bool buyProduct(const std::string& product) const;

    std::string onClick() const;

private:
    NPCType type;
    NPCAttributes attributes;

    bool hasCommand(std::string& command) const;
};

#endif
