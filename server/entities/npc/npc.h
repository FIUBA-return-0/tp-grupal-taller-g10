
#ifndef NPC_H
#define NPC_H

#include <cstddef>
#include <cstdint>
#include <map>
#include <set>
#include <string>
#include <unordered_map>

#include "../../../common/configuration_structs.h"
#include "common/npc_type.h"

#include "npc_attributes.h"

class NonPlayableCharacter {
public:
    explicit NonPlayableCharacter(NPCType type, const std::map<NPCType, NPCConfig>& npcs);

    NPCType getType() const;

    const std::string& getName() const;

    const std::unordered_map<ItemType, item_t>& getCatalog() const;

    int sellProduct(const ItemType& product, uint16_t balance, uint8_t amount,
                    uint8_t price_percent) const;

    bool buyProduct(const ItemType& product) const;

    item_t itemFor(const ItemType type, const uint16_t amount) const;

    const std::set<std::string>& onClick() const;

    void advanceDay();

    std::size_t getDailyOffset() const;

    void restoreDailyOffset(std::size_t offset);

private:
    NPCType type;
    NPCAttributes attributes;
    Catalog active_catalog;
    std::size_t daily_offset;

    bool hasCommand(const std::string& command) const;

    void updateCatalog();
};

#endif
