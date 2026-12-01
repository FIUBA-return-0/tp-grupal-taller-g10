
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

    [[nodiscard]] NPCType getType() const;

    [[nodiscard]] const std::string& getName() const;

    [[nodiscard]] const std::unordered_map<ItemType, item_t>& getCatalog() const;

    [[nodiscard]] int sellProduct(const ItemType& product, uint16_t balance, uint8_t amount,
                                  uint8_t price_percent) const;

    [[nodiscard]] bool buyProduct(const ItemType& product) const;

    [[nodiscard]] item_t itemFor(ItemType type, uint16_t amount) const;

    [[nodiscard]] const std::set<std::string>& onClick() const;

    void advanceDay();

    [[nodiscard]] size_t getDailyOffset() const;

    void restoreDailyOffset(std::size_t offset);

private:
    NPCType type;
    NPCAttributes attributes;
    Catalog active_catalog;
    std::size_t daily_offset;

    [[nodiscard]] bool hasCommand(const std::string& command) const;

    void updateCatalog();
};

#endif
