
#include "npc_attributes.h"

#include <stdexcept>
#include <utility>

#include "../../../common/configuration_structs.h"
#include "server/messages.h"

NPCAttributes::NPCAttributes(std::string name, const std::vector<item_t>& products,
                             const std::set<std::string>& commands, const uint16_t daily_items):
        name(std::move(name)), commands(commands), products(products), daily_items(daily_items) {

    for (const auto& item: products) {
        catalog.add(item);
    }
}

NPCAttributes NPCAttributes::attributesOf(const NPCType type,
                                          const std::map<NPCType, NPCConfig>& npcs) {

    const auto it = npcs.find(type);

    if (it == npcs.end()) {
        throw std::invalid_argument(NPC_NOT_IN_CONFIG);
    }

    const NPCConfig& config = it->second;

    return NPCAttributes(config.name, config.items, config.commands, config.daily_items);
}
