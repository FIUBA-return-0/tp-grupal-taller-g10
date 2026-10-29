#ifndef NPC_H
#define NPC_H

#include <string>

#include "npc_utils/npc_attributes.h"

class NonPlayableCharacter {
public:
    explicit NonPlayableCharacter(NPCType type);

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
