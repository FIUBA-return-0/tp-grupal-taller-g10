#include "npc_attributes.h"

#include <optional>
#include <stdexcept>

#include "../../configuration.h"

// valores hardcodeados, los precios de los productos salen del `.toml`

NPCAttributes attributesOf(NPCType t, const std::map<NPCType, NPCConfig>& npcs) {
    const NPCConfig& cfg = npcs.at(t);

    Catalog c;
    for (const auto& item: cfg.items) {
        c.add({item.category, item.name, item.buy_price, item.sell_price});
    }
    return {cfg.name, c, cfg.commands};
}
