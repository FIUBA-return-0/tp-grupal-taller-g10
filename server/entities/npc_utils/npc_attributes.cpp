#include "npc_attributes.h"

#include <optional>
#include <stdexcept>

#include "../../configuration.h"

// valores hardcodeados, los precios de los productos salen del `.toml`

NPCAttributes attributesOf(NPCType t) {
    const GameConfig game_config = Configuration::getInstance()->getGameConfig();
    const NPCConfig& cfg = game_config.npcs.at(t);

    Catalog c;
    for (const auto& item: cfg.items) {
        c.add({item.category, item.name, item.buy_price, item.sell_price});
    }
    return {cfg.name, c, cfg.commands};
}
